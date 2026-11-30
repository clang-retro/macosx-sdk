#!/usr/bin/env python3
"""Import the Toolbox definitions of clang-retro/mac-sdk for Mac OS X.

Usage: import-carbon-defs.py MAC_SDK [FRAMEWORK...]

MAC_SDK is a clone of clang-retro/mac-sdk. Its defs/*.yaml describe the
classic Mac OS Toolbox (they come from Multiversal Interfaces). This
script writes the parts that Mac OS X also has into
headers/carbon/<FRAMEWORK>/<HEADER>.yaml. tools/gen-carbon.py makes the
headers from these files.

The script does these steps for each definition file of LAYOUT:
  1. It removes the items for the classic Mac OS only: low-memory
     globals, trap dispatchers, verbatim text, and the items for
     Executor or for the classic API.
  2. It removes the 68k data of the functions (traps, registers, glue).
  3. It keeps a function only if a framework of the FRAMEWORK list
     exports it in a release from 10.0 to 10.5. It puts the function
     into the header of that framework.
  4. It removes the names that the Darwin headers of CarbonCore
     (MacTypes.h, MacErrors.h, ...) already declare.

The script does not write over a file that is already there, because
we change the files by hand after the import. Remove a file to import
it again.
"""

import collections
import os
import re
import subprocess
import sys

import yaml

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CARBON = os.path.join(HERE, "headers", "carbon")
RELEASES = ["10.0", "10.1", "10.2", "10.3", "10.4", "10.5"]

# The header of each definition file, for each framework that exports
# its functions. The first framework is the one that gets the types.
LAYOUT = {
    "AliasMgr": {"CarbonCore": "Aliases"},
    "BinaryDecimal": {"CarbonCore": "fp"},
    "CStringGlue": {"CarbonCore": "TextUtils"},
    "CodeFragments": {"CarbonCore": "CodeFragments"},
    "Collections": {"CarbonCore": "Collections"},
    "Components": {"CarbonCore": "Components"},
    "DeviceMgr": {"CarbonCore": "Devices"},
    "DriverServices": {"CarbonCore": "DriverServices"},
    "FileMgr": {"CarbonCore": "Files"},
    "Finder": {"CarbonCore": "Finder"},
    "Gestalt": {"CarbonCore": "Gestalt"},
    "IntlUtil": {"CarbonCore": "IntlResources"},
    "MemoryMgr": {"CarbonCore": "MacMemory"},
    "MixedMode": {"CarbonCore": "MixedMode"},
    "Multiprocessing": {"CarbonCore": "Multiprocessing"},
    "OSUtil": {"CarbonCore": "OSUtils"},
    "PEFBinaryFormat": {"CarbonCore": "PEFBinaryFormat"},
    "ResourceMgr": {"CarbonCore": "Resources"},
    "ScriptMgr": {"CarbonCore": "Script"},
    "TextCommon": {"CarbonCore": "TextCommon"},
    "TextEncodingConverter": {"CarbonCore": "TextEncodingConverter"},
    "Threads": {"CarbonCore": "Threads"},
    "TimeMgr": {"CarbonCore": "Timer"},
    "ToolboxUtil": {"CarbonCore": "ToolUtils"},
    "UnicodeConverter": {"CarbonCore": "UnicodeConverter"},
    "Keychain": {"OSServices": "KeychainCore", "SecurityHI": "KeychainHI"},
    "OpenTransport": {"OSServices": "OpenTransport"},
    "OpenTransportProviders": {"OSServices": "OpenTransportProviders"},
    "Power": {"OSServices": "Power"},
    "SCSI": {"OSServices": "SCSI"},
    "QuickDraw": {"QD": "Quickdraw"},
    "CQuickDraw": {"QD": "Quickdraw.CQuickDraw"},
    "FontMgr": {"QD": "Fonts"},
    "Displays": {"QD": "Displays"},
    "AppleEvents": {"AE": "AppleEvents"},
    "SpeechManager": {"SpeechSynthesis": "SpeechSynthesis"},
    "ProcessMgr": {"HIServices": "Processes"},
    "Iconutil": {"HIServices": "Icons"},
    "EventMgr": {"HIToolbox": "Events"},
    "ToolboxEvent": {"HIToolbox": "Events.Toolbox"},
    "OSEvent": {"HIToolbox": "Events.OS"},
    "WindowMgr": {"HIToolbox": "MacWindows"},
    "MenuMgr": {"HIToolbox": "Menus"},
    "ControlMgr": {"HIToolbox": "Controls"},
    "DialogMgr": {"HIToolbox": "Dialogs"},
    "TextEdit": {"HIToolbox": "TextEdit"},
    "ListMgr": {"HIToolbox": "Lists"},
    "Appearance": {"HIToolbox": "Appearance"},
    "ScrapMgr": {"HIToolbox": "Scrap"},
    "DragMgr": {"HIToolbox": "Drag"},
    "HelpMgr": {"HIToolbox": "MacHelp"},
    "NotifyMgr": {"HIToolbox": "Notification"},
    "ContextualMenus": {"HIToolbox": "ContextualMenu"},
    "TextServices": {"HIToolbox": "TextServices"},
    "Navigation": {"NavigationServices": "Navigation"},
    "URLAccess": {"SecurityHI": "URLAccess"},
    "QuickTime": {"QuickTime": "ImageCompression"},
}

# The definition files whose items go into more than one header of their
# framework. The items follow the order of Inside Macintosh. The name of
# each item that starts a section is in the list (an enum without a name
# has the name of its first value). The items of a section go into its
# header. The items before the first section go into the header of LAYOUT.
SECTIONS = {
    "QuickTime": [
        ("EnterMovies", "Movies"),
        ("MatrixRecord", "ImageCompression"),
        ("TrackRecord", "Movies"),
        ("ClockNewCallBack", "QuickTimeComponents"),
        ("SeqGrabComponent", "QuickTimeComponents"),
        ("handlerHasSpatial", "MediaHandlers"),
        ("CodecCapabilities", "ImageCodec"),
        ("gestaltCompressionMgr", "ImageCompression"),
    ],
}

# The keys of a function or a callback that Mac OS X uses.
KEEP = {"name", "return", "args", "variants", "callconv"}
# The top-level items that are only for the classic Mac OS.
CLASSIC = {"lowmem", "dispatcher", "verbatim"}

NOTICE = """\
# SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
# Imported by tools/import-carbon-defs.py from defs/%s.yaml of
# clang-retro/mac-sdk (commit %s), which comes from Multiversal
# Interfaces (LICENSES/COPYING.multiversal). Changed by hand after the
# import: see the git log.
"""


def exported():
    """Return a map from each exported C name to the frameworks that export it."""
    out = collections.defaultdict(set)
    for rel in RELEASES:
        lib = None
        with open(os.path.join(HERE, "exports", rel, "ppc.exports")) as f:
            for line in f:
                p = line.split()
                if not p:
                    continue
                if p[0] == "library":
                    lib = p[1].split("/")[-1]
                elif p[0] in ("T", "D", "W") and len(p) == 2 and p[1].startswith("_"):
                    out[p[1][1:]].add(lib)
    return out


def darwin_names():
    """Return the names that the Darwin headers of CarbonCore declare."""
    hdir = os.path.join(HERE, "frameworks", "CoreServices.framework", "Frameworks",
                        "CarbonCore.framework", "Headers")
    names = set()
    for name in ("ConditionalMacros.h", "MacTypes.h", "MacErrors.h", "Endian.h"):
        with open(os.path.join(hdir, name), encoding="latin-1") as f:
            text = f.read()
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
        names.update(re.findall(r"[A-Za-z_]\w*", text))
    return names


def defined_names():
    """Return the names that the definition files in headers/carbon declare."""
    sys.path.insert(0, os.path.join(HERE, "tools"))
    gen = __import__("gen-carbon")
    return set().union(*[h.declared for h in gen.Generator().headers])


def classic_only(item):
    """Tell if ITEM is for Executor or the classic API only."""
    only = [str(x).lower() for x in listify(item.get("only-for"))]
    return bool(only) or item.get("api") == "classic"


def listify(x):
    """Return X as a list."""
    if x is None:
        return []
    return x if isinstance(x, list) else [x]


def main_elem(item):
    """Return the kind and the body of the definition ITEM."""
    for k, v in item.items():
        if k not in ("only-for", "not-for", "api"):
            return k, v
    return None, None


def clean_function(v):
    """Return the function V without its 68k and Executor data."""
    out = {k: v[k] for k in ("name", "return", "args", "callconv") if k in v}
    if out.get("callconv") in ("pascal", None):
        out.pop("callconv", None)
    # A TrapBit argument is a bit of the 68k trap word, not an argument.
    out["args"] = [{"name": a.get("name"), "type": a["type"]} for a in out.get("args") or []
                   if not str(a.get("register", "")).startswith("TrapBit")]
    if not out["args"]:
        del out["args"]
    return out


def import_file(path, layout, exports, skip, sections=()):
    """Return the items of the definition file PATH.

    The keys of the result are pairs of a framework and a header. A
    function goes to the first framework of LAYOUT that exports it. The
    other items go to the first framework of LAYOUT. SECTIONS (see
    SECTIONS) can change the header of the items.
    """
    with open(path) as f:
        data = yaml.safe_load(f) or []
    first = next(iter(layout))
    starts = dict(sections)
    section = None
    out = collections.defaultdict(list)
    for item in data:
        if not isinstance(item, dict) or classic_only(item):
            continue
        kind, v = main_elem(item)
        if kind in CLASSIC or kind == "not" or not isinstance(v, dict):
            continue
        name = v.get("name")
        key = name
        if kind == "enum" and not name and v.get("values"):
            key = v["values"][0].get("name")
        section = starts.get(key, section)
        if kind == "function":
            for n in dict.fromkeys([name] + list(v.get("variants") or [])):
                fws = [fw for fw in layout if fw in exports.get(n, ())]
                if fws:
                    f2 = clean_function(v)
                    f2["name"] = n
                    out[fws[0], section or layout[fws[0]]].append({"function": f2})
            continue
        if name in skip:
            continue
        if kind == "funptr":
            v = clean_function(v)
        elif kind == "enum":
            v = dict(v)
            v["values"] = [{k: x[k] for k in ("name", "value", "old_name") if k in x}
                           for x in v["values"] if x["name"] not in skip]
            if not v["values"]:
                continue
        v = {k: x for k, x in v.items() if k != "comment"}
        out[first, section or layout[first]].append({kind: strip_comments(v)})
    return out


def strip_comments(v):
    """Return V without the comment keys at any depth."""
    if isinstance(v, dict):
        return {k: strip_comments(x) for k, x in v.items() if k != "comment"}
    if isinstance(v, list):
        return [strip_comments(x) for x in v]
    return v


def main():
    """Import the definition files of the frameworks that the command line names."""
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    macsdk = sys.argv[1]
    want = set(sys.argv[2:]) or {fw for lay in LAYOUT.values() for fw in lay}
    rev = subprocess.run(["git", "-C", macsdk, "rev-parse", "--short", "HEAD"],
                         capture_output=True, text=True).stdout.strip() or "unknown"
    exports, skip = exported(), darwin_names() | defined_names()
    for defs, layout in LAYOUT.items():
        layout = {fw: h for fw, h in layout.items() if fw in want}
        if not layout:
            continue
        items = import_file(os.path.join(macsdk, "defs", defs + ".yaml"), layout,
                            exports, skip, SECTIONS.get(defs, ()))
        for (fw, header), part in items.items():
            dest = os.path.join(CARBON, fw, header + ".yaml")
            if os.path.exists(dest):
                continue
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            with open(dest, "w") as f:
                f.write(NOTICE % (defs, rev))
                yaml.safe_dump(part, f, sort_keys=False, width=100)
            print("%s: %d items" % (os.path.relpath(dest, HERE), len(part)))
            # The next definition files do not declare these names again.
            skip |= defined_names()


if __name__ == "__main__":
    main()
