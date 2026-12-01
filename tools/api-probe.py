#!/usr/bin/env python3
"""Measure the API of a framework, and compare two measurements.

Usage:
  api-probe.py facts SYSROOT FRAMEWORK HEADER OUT.json
  api-probe.py compare OURS.json THEIRS.json

The "facts" command compiles HEADER (for example CoreMedia/CoreMedia.h)
with clang against SYSROOT, for i386 and x86_64. It records each
declaration that a header of FRAMEWORK (for example CoreMedia) makes:

  * the names of the functions, variables, types, enum constants and
    macros;
  * a short hash of the spelled type of each function, each parameter,
    each variable and each typedef;
  * the value of each enum constant;
  * the size and the alignment of each struct, and the offset of each
    field;
  * a short hash of the body of each macro, and the value of each macro
    that is an integer constant.

The file has only names, hashes and numbers. It has no header text, thus
a measurement of a vendor SDK can leave the machine that has the SDK.

The "compare" command prints each difference between two measurements:
the names that only one side has, and the names that have a different
hash or number. It returns 1 when there are differences.
"""
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile

ARCHES = ("i386", "x86_64")
CLANG = os.environ.get("CLANG", "clang")


def short_hash(text):
    """Return a short hash of TEXT, with the white space made uniform."""
    text = re.sub(r"\s+", " ", text).strip()
    return hashlib.sha256(text.encode()).hexdigest()[:10]


def clang_args(sysroot, arch):
    """Return the clang arguments that compile for ARCH against SYSROOT (Mac OS X 10.7)."""
    return [CLANG, "--target=%s-apple-macosx10.7" % arch, "-isysroot", sysroot,
            "-F", os.path.join(sysroot, "System/Library/Frameworks"),
            "-fblocks", "-w", "-ferror-limit=0", "-x", "c"]


def ast(sysroot, arch, source):
    """Return the JSON syntax tree of the C text SOURCE, and the number of errors."""
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as f:
        f.write(source)
        path = f.name
    try:
        p = subprocess.run(clang_args(sysroot, arch) + ["-fsyntax-only", "-Xclang", "-ast-dump=json", path],
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True,
                           encoding="latin-1")
    finally:
        os.unlink(path)
    errors = p.stderr.count("error:")
    return json.loads(p.stdout), errors


def in_framework(path, framework):
    """Return true when PATH is a header of FRAMEWORK."""
    return path is not None and ("/%s.framework/" % framework) in path


def walk_top(tree, framework):
    """Yield the top-level declarations of TREE that a header of FRAMEWORK makes.

    The JSON tree gives the file of a location only when the file changes,
    thus the function remembers the last file.
    """
    current = None
    for node in tree.get("inner", []):
        loc = node.get("loc", {})
        for part in (loc, loc.get("spellingLoc", {}), loc.get("expansionLoc", {})):
            if "file" in part:
                current = part["file"]
        rng = node.get("range", {}).get("begin", {})
        for part in (rng, rng.get("spellingLoc", {}), rng.get("expansionLoc", {})):
            if "file" in part:
                current = part["file"]
        if in_framework(current, framework) and not node.get("isImplicit"):
            yield node


def find_value(node):
    """Return the first constant value in NODE or in its children."""
    if "value" in node:
        return node["value"]
    for child in node.get("inner", []):
        value = find_value(child)
        if value is not None:
            return value
    return None


def declarations(tree, framework):
    """Collect the declarations of FRAMEWORK in TREE.

    The function returns a dictionary of kinds (functions, variables,
    typedefs, enums, records). The records are the struct types that
    have a typedef name, with the names of their fields.
    """
    out = {"functions": {}, "variables": {}, "typedefs": {}, "enums": [], "records": {}}
    anonymous = {}
    for node in walk_top(tree, framework):
        kind = node["kind"]
        name = node.get("name")
        if kind == "FunctionDecl":
            params = [short_hash(p["type"]["qualType"]) for p in node.get("inner", [])
                      if p["kind"] == "ParmVarDecl"]
            out["functions"][name] = {"type": short_hash(node["type"]["qualType"]), "params": params}
        elif kind == "VarDecl":
            out["variables"][name] = short_hash(node["type"]["qualType"])
        elif kind == "EnumDecl":
            for c in node.get("inner", []):
                if c["kind"] == "EnumConstantDecl":
                    out["enums"].append(c["name"])
        elif kind == "RecordDecl" and node.get("completeDefinition"):
            fields = [f["name"] for f in node.get("inner", []) if f["kind"] == "FieldDecl" and f.get("name")]
            if name:
                out["records"]["struct " + name] = fields
            anonymous[node["id"]] = fields
        elif kind == "TypedefDecl":
            out["typedefs"][name] = short_hash(node["type"]["qualType"])
            owned = node.get("inner", [{}])[0].get("ownedTagDecl") if node.get("inner") else None
            if owned is None:
                inner = node.get("inner", [{}])[0]
                owned = inner.get("decl") if inner.get("kind") == "RecordType" else None
                for child in inner.get("inner", []):
                    if child.get("kind") == "RecordType":
                        owned = child.get("decl")
            if owned and owned.get("id") in anonymous:
                out["records"][name] = anonymous[owned["id"]]
    return out


def macros(sysroot, arch, header, framework):
    """Return the object-like and function-like macros of FRAMEWORK, with a hash of each body."""
    p = subprocess.run(clang_args(sysroot, arch) + ["-E", "-dD", "-"], input="#include <%s>\n" % header,
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True,
                           encoding="latin-1")
    out = {}
    current = None
    for line in p.stdout.splitlines():
        m = re.match(r'#\s*(?:line\s+)?\d+\s+"([^"]*)"', line)
        if m:
            current = m.group(1)
            continue
        m = re.match(r"#define\s+([A-Za-z_]\w*)(\([^)]*\))?\s*(.*)", line)
        if m and in_framework(current, framework):
            name, args, body = m.groups()
            if name.endswith("_H") or name.startswith("__"):
                continue
            integer = not args and re.match(r"^[\w\s()<>|&+\-~*'.]*$", body) is not None and \
                re.search(r"\bk(CV|CF)\w*|CFSTR", body) is None and body.strip() != ""
            out[name] = {"body": short_hash((args or "") + " " + body), "function": bool(args),
                         "integer": integer}
    return out


def numbers(sysroot, arch, header, names):
    """Return the values of the integer constant expressions NAMES (a dictionary of key to expression).

    Each expression becomes an enum constant of a probe file. An expression
    that is not an integer constant gets no value: the function measures
    it in a file of its own when the probe file has errors.
    """
    keys = sorted(names)

    def probe(subset):
        lines = ["#include <%s>" % header]
        for i, key in enumerate(subset):
            lines.append("enum { probe_%d = (%s) };" % (i, names[key]))
        tree, errors = ast(sysroot, arch, "\n".join(lines) + "\n")
        values = {}
        for node in tree.get("inner", []):
            if node["kind"] == "EnumDecl":
                for c in node.get("inner", []):
                    m = re.match(r"probe_(\d+)$", c.get("name", ""))
                    if m:
                        value = find_value(c)
                        if value is not None:
                            values[subset[int(m.group(1))]] = int(value)
        return values, errors

    values, errors = probe(keys)
    if errors:
        # Measure again, in halves, the part with the errors.
        def split(subset):
            got, errs = probe(subset)
            if not errs:
                return got
            if len(subset) == 1:
                return {}
            half = len(subset) // 2
            got = split(subset[:half])
            got.update(split(subset[half:]))
            return got
        values = split(keys)
    return values


def facts(sysroot, framework, header):
    """Measure the API of FRAMEWORK in SYSROOT for each architecture (see the module documentation)."""
    result = {}
    for arch in ARCHES:
        tree, errors = ast(sysroot, arch, "#include <%s>\n" % header)
        decl = declarations(tree, framework)
        mac = macros(sysroot, arch, header, framework)
        exprs = {"enum " + n: n for n in decl["enums"]}
        for rec, fields in decl["records"].items():
            exprs["sizeof " + rec] = "sizeof(%s)" % rec
            exprs["alignof " + rec] = "_Alignof(%s)" % rec
            for f in fields:
                exprs["offsetof %s.%s" % (rec, f)] = "__builtin_offsetof(%s, %s)" % (rec, f)
        for name, m in mac.items():
            if m["integer"]:
                exprs["macro " + name] = name
        values = numbers(sysroot, arch, header, exprs)
        result[arch] = {
            "errors": errors,
            "functions": decl["functions"],
            "variables": decl["variables"],
            "typedefs": decl["typedefs"],
            "macros": {n: m["body"] for n, m in mac.items()},
            "values": {k: v for k, v in values.items()},
            "enums": sorted(decl["enums"]),
        }
    return result


def compare(ours, theirs):
    """Print the differences between two measurements; return their number."""
    count = 0
    for arch in ARCHES:
        a, b = ours.get(arch, {}), theirs.get(arch, {})
        print("%s: errors %s / %s" % (arch, a.get("errors"), b.get("errors")))
        for kind in ("functions", "variables", "typedefs", "macros", "values"):
            x, y = a.get(kind, {}), b.get(kind, {})
            for name in sorted(set(x) | set(y)):
                if name not in y:
                    print("%s %s only ours: %s" % (arch, kind, name))
                elif name not in x:
                    print("%s %s only theirs: %s" % (arch, kind, name))
                elif x[name] != y[name]:
                    detail = ""
                    if kind == "values":
                        detail = " (%s / %s)" % (x[name], y[name])
                    elif kind == "functions":
                        pa, pb = x[name]["params"], y[name]["params"]
                        bad = [str(i) for i in range(max(len(pa), len(pb)))
                               if i >= len(pa) or i >= len(pb) or pa[i] != pb[i]]
                        detail = " (params %s)" % (",".join(bad) or "none: return type")
                    elif kind == "macros":
                        detail = ""
                    print("%s %s differ: %s%s" % (arch, kind, name, detail))
                else:
                    continue
                count += 1
    return count


def main():
    """Run the command of the command line (see the module documentation)."""
    if len(sys.argv) == 6 and sys.argv[1] == "facts":
        _, _, sysroot, framework, header, out = sys.argv
        with open(out, "w") as f:
            json.dump(facts(os.path.expanduser(sysroot), framework, header), f, indent=1, sort_keys=True)
    elif len(sys.argv) == 4 and sys.argv[1] == "compare":
        with open(sys.argv[2]) as f:
            ours = json.load(f)
        with open(sys.argv[3]) as f:
            theirs = json.load(f)
        sys.exit(1 if compare(ours, theirs) else 0)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
