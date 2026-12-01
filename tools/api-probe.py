#!/usr/bin/env python3
"""Measure the API of a framework, and compare two measurements.

Usage:
  api-probe.py facts SYSROOT FRAMEWORK HEADER OUT.json [c|objective-c]
  api-probe.py compare OURS.json THEIRS.json

HEADER is one header, a list of headers with commas between them, or
FRAMEWORK/* for all the headers of FRAMEWORK.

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
    that is an integer constant;
  * in Objective-C (the last argument is objective-c): the superclass,
    the protocols and a hash of the instance variables of each class,
    and a hash of the types of each method and property;
  * the name of the header file of each declaration;
  * the names and the numeric values in the body of each macro;
  * the file, the line and the quoted names of each compiler error.

The environment variable PROBE_INCLUDE names an extra include folder,
for example a folder with empty files for headers that the SDK does
not have.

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

ARCHES = tuple(os.environ.get("PROBE_ARCHES", "i386 x86_64").split())
CLANG = os.environ.get("CLANG", "clang")
LANG = "c"
PROPERTY_ATTRIBUTES = ("readonly", "readwrite", "assign", "retain", "copy", "nonatomic", "atomic", "strong",
                       "weak", "unsafe_unretained")


def short_hash(text):
    """Return a short hash of TEXT, with the white space made uniform."""
    text = re.sub(r"\s+", " ", text).strip()
    return hashlib.sha256(text.encode()).hexdigest()[:10]


def clang_args(sysroot, arch):
    """Return the clang arguments that compile for ARCH against SYSROOT (PROBE_TARGET, by default Mac OS X 10.7)."""
    extra = ["-I", os.environ["PROBE_INCLUDE"]] if os.environ.get("PROBE_INCLUDE") else []
    extra += os.environ.get("PROBE_CFLAGS", "").split()
    return [CLANG, "--target=%s-apple-macosx%s" % (arch, os.environ.get("PROBE_TARGET", "10.7")), "-isysroot", sysroot,
            "-F", os.path.join(sysroot, "System/Library/Frameworks"),
            "-fblocks", "-w", "-ferror-limit=0"] + extra + ["-x", LANG]


def ast(sysroot, arch, source):
    """Return the JSON syntax tree of the C text SOURCE, and the number of errors."""
    with tempfile.NamedTemporaryFile("w", suffix=".m" if LANG == "objective-c" else ".c", delete=False) as f:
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


def includes(sysroot, header):
    """Return the include lines of HEADER.

    HEADER is a header (CoreMedia/CoreMedia.h), a list of headers with
    commas between them, or FRAMEWORK/* for all the headers of FRAMEWORK.
    """
    names = []
    for item in header.split(","):
        if item.endswith("/*"):
            fw = item[:-2]
            folder = os.path.join(sysroot, "System/Library/Frameworks/%s.framework/Headers" % fw)
            names += ["%s/%s" % (fw, f) for f in sorted(os.listdir(folder)) if f.endswith(".h")]
        else:
            names.append(item)
    return "".join("#include <%s>\n" % n for n in names)


def error_places(sysroot, arch, header):
    """Return the place of each error of the headers HEADER and the names in its message.

    Each item is "FILE:LINE NAME NAME ...", with the base name of the
    file and only the quoted names of the message (no header text).
    """
    p = subprocess.run(clang_args(sysroot, arch) + ["-fsyntax-only", "-"], input=includes(sysroot, header),
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True,
                       encoding="latin-1")
    places = []
    for m in re.finditer(r"^(\S+?):(\d+):\d+: (?:fatal )?error: (.*)$", p.stderr, re.M):
        names = re.findall(r"'([A-Za-z_][\w./]*)'", m.group(3))
        places.append(" ".join(["%s:%s" % (os.path.basename(m.group(1)), m.group(2))] + names))
    return places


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
            yield node, current


def find_value(node):
    """Return the first constant value in NODE or in its children."""
    if "value" in node:
        return node["value"]
    for child in node.get("inner", []):
        value = find_value(child)
        if value is not None:
            return value
    return None


def method_types(node):
    """Return the hash of the return type and of the parameter types of the method NODE."""
    params = [short_hash(p["type"]["qualType"]) for p in node.get("inner", []) if p["kind"] == "ParmVarDecl"]
    ret = short_hash(node.get("returnType", {}).get("qualType", ""))
    return {"type": short_hash(" ".join([ret] + params + [str(node.get("variadic", False))])), "params": params,
            "return": ret}


def objc_container(node, out, header):
    """Record the Objective-C class, protocol or category NODE (and its methods and properties) in OUT."""
    kind = node["kind"]
    inner = node.get("inner", [])
    protocols = sorted(p["name"] for p in node.get("protocols", []))
    if kind == "ObjCInterfaceDecl":
        if not inner and "super" not in node:
            return  # a forward declaration (@class)
        owner = node["name"]
        ivars = [(i["name"], i["type"]["qualType"], i.get("access", "")) for i in inner if i["kind"] == "ObjCIvarDecl"]
        out["classes"][owner] = {"super": node.get("super", {}).get("name"), "protocols": protocols,
                                 "ivars": short_hash(repr(ivars))}
    elif kind == "ObjCProtocolDecl":
        if not inner and not protocols:
            return  # a forward declaration (@protocol)
        owner = "<%s>" % node["name"]
        out["protocols"][node["name"]] = protocols
    else:
        owner = node.get("interface", {}).get("name", "?")
        out["categories"]["%s(%s)" % (owner, node.get("name", ""))] = protocols
        out["files"].setdefault("%s(%s)" % (owner, node.get("name", "")), header)
    for child in inner:
        if child["kind"] == "ObjCMethodDecl" and not child.get("isImplicit"):
            key = "%s[%s %s]" % ("-" if child.get("instance") else "+", owner, child["name"])
            types = method_types(child)
            if child.get("implementationControl") == "optional":
                types["optional"] = True
            out["methods"][key] = types
            out["files"].setdefault(key, header)
        elif child["kind"] == "ObjCPropertyDecl":
            attrs = [a for a in PROPERTY_ATTRIBUTES if child.get(a)]
            for accessor in ("getter", "setter"):
                if accessor in child:
                    attrs.append("%s=%s" % (accessor, child[accessor].get("name")))
            key = "%s.%s" % (owner, child["name"])
            out["properties"][key] = short_hash(child["type"]["qualType"] + " " + ",".join(attrs))
            out["files"].setdefault(key, header)


def declarations(tree, framework):
    """Collect the declarations of FRAMEWORK in TREE.

    The function returns a dictionary of kinds (functions, variables,
    typedefs, enums, records). The records are the struct types that
    have a typedef name, with the names of their fields.
    """
    out = {"functions": {}, "variables": {}, "typedefs": {}, "enums": [], "records": {}, "classes": {},
           "protocols": {}, "categories": {}, "methods": {}, "properties": {}, "files": {}}
    anonymous = {}
    for node, path in walk_top(tree, framework):
        kind = node["kind"]
        name = node.get("name")
        if name:
            out["files"].setdefault(name, os.path.basename(path))
        if kind in ("ObjCInterfaceDecl", "ObjCProtocolDecl", "ObjCCategoryDecl"):
            objc_container(node, out, os.path.basename(path))
        elif kind == "FunctionDecl":
            params = [short_hash(p["type"]["qualType"]) for p in node.get("inner", [])
                      if p["kind"] == "ParmVarDecl"]
            out["functions"][name] = {"type": short_hash(node["type"]["qualType"]), "params": params}
        elif kind == "VarDecl":
            out["variables"][name] = short_hash(node["type"]["qualType"])
        elif kind == "EnumDecl":
            for c in node.get("inner", []):
                if c["kind"] == "EnumConstantDecl":
                    out["enums"].append(c["name"])
                    out["files"].setdefault(c["name"], os.path.basename(path))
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
                for child in inner.get("inner", []) if inner.get("kind") != "PointerType" else []:
                    if child.get("kind") == "RecordType":
                        owned = child.get("decl")
            if owned and owned.get("id") in anonymous:
                out["records"][name] = anonymous[owned["id"]]
    return out


def literal_values(body):
    """Return the values of the numeric literals of the macro body BODY, in order.

    The values are numbers only. They let a header writer find a body
    that agrees with the measured hash without the text of the body.
    """
    values = []
    for lit in re.findall(r"(?:^|[^\w.])(0[xX][0-9A-Fa-f]+|\d+\.\d*(?:[eE][-+]?\d+)?|\d+)[uUlLfF]*", body):
        if lit[:2] in ("0x", "0X"):
            values.append(int(lit, 16))
        elif "." in lit:
            values.append(float(lit))
        elif len(lit) > 1 and lit[0] == "0":
            values.append(int(lit, 8))
        else:
            values.append(int(lit))
    return values


def macros(sysroot, arch, header, framework):
    """Return the object-like and function-like macros of FRAMEWORK, with a hash of each body."""
    p = subprocess.run(clang_args(sysroot, arch) + ["-E", "-dD", "-"], input=includes(sysroot, header),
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
                         "integer": integer, "names": re.findall(r"\b[A-Za-z_]\w*\b", body),
                         "numbers": literal_values(body)}
    return out


def numbers(sysroot, arch, header, names):
    """Return the values of the integer constant expressions NAMES (a dictionary of key to expression).

    Each expression becomes an enum constant of a probe file. An expression
    that is not an integer constant gets no value: the function measures
    it in a file of its own when the probe file has errors.
    """
    keys = sorted(names)

    def probe(subset):
        """Compile the values of the keys SUBSET and return the values and the errors."""
        lines = [includes(sysroot, header)]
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
            """Measure SUBSET again in halves and return the values that compile."""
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
        tree, errors = ast(sysroot, arch, includes(sysroot, header))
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
            "macro_parts": {n: {"names": m["names"], "numbers": m["numbers"]} for n, m in mac.items()},
            "error_places": error_places(sysroot, arch, header),
            "values": {k: v for k, v in values.items()},
            "enums": sorted(decl["enums"]),
            "classes": decl["classes"],
            "protocols": decl["protocols"],
            "categories": decl["categories"],
            "methods": decl["methods"],
            "properties": decl["properties"],
            "files": decl["files"],
        }
    return result


def compare(ours, theirs):
    """Print the differences between two measurements; return their number."""
    count = 0
    for arch in ARCHES:
        a, b = ours.get(arch, {}), theirs.get(arch, {})
        print("%s: errors %s / %s" % (arch, a.get("errors"), b.get("errors")))
        for kind in ("functions", "variables", "typedefs", "macros", "values", "classes", "protocols", "categories",
                     "methods", "properties"):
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
                    elif kind in ("functions", "methods"):
                        pa, pb = x[name]["params"], y[name]["params"]
                        bad = [str(i) for i in range(max(len(pa), len(pb)))
                               if i >= len(pa) or i >= len(pb) or pa[i] != pb[i]]
                        detail = " (params %s)" % (",".join(bad) or "none: return type")
                    elif kind == "macros":
                        pa = a.get("macro_parts", {}).get(name)
                        pb = b.get("macro_parts", {}).get(name)
                        detail = " (parts %s / %s)" % (pa, pb) if pa and pb and pa != pb else ""
                    print("%s %s differ: %s%s" % (arch, kind, name, detail))
                else:
                    continue
                count += 1
    return count


def main():
    """Run the command of the command line (see the module documentation)."""
    if len(sys.argv) in (6, 7) and sys.argv[1] == "facts":
        global LANG
        _, _, sysroot, framework, header, out = sys.argv[:6]
        if len(sys.argv) == 7:
            LANG = sys.argv[6]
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
