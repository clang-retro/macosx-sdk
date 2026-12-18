#!/usr/bin/env python3
"""Generate the OpenGL headers of the OpenGL framework.

Usage: gen-gl.py GL_XML

GL_XML is the Khronos OpenGL API registry
(https://github.com/KhronosGroup/OpenGL-Registry, xml/gl.xml). The
script reads it and the exports of libGL.dylib in exports/10.4 to
exports/10.7, and writes these files to frameworks/OpenGL.framework/Headers:

  - gl.h: the OpenGL versions whose functions libGL of Mac OS X 10.4
    exports (1.0 to 1.5), and the functions of OpenGL 2.0 and 2.1 that
    libGL of 10.4 or 10.5 exports.
  - glext.h: the extensions whose functions libGL of 10.4 to 10.7
    exports, the extensions in ENUM_ONLY, which have no functions, and
    the Apple and ATI extensions in EXTRA, which the registry does not
    have.
  - gl3.h: the core profile of OpenGL 3.2 (Mac OS X 10.7), with the
    functions that libGL of 10.7 exports, and the core profile of
    OpenGL 4.1 (Mac OS X 10.9), with the functions that libGL of 10.9
    exports, in a block for 10.9.
  - gl3ext.h: the ARB extensions of the core profile in GL3_EXTENSIONS
    whose functions libGL of 10.9 exports (Mac OS X 10.9).

A function that libGL of 10.4 does not export is in a block
"#if MAC_OS_X_VERSION_MAX_ALLOWED >= R" of the first release R that
exports it. An extension is in glext.h when libGL exports half of its
functions or more; glext.h then declares only the functions that libGL
exports. An extension that only libGL of 10.6 or later exports is in a
block of that release.
  - gliDispatch.h: the table of the functions of OpenGL 1.0 and 1.1 that
    a CGL context holds (see CGLContext.h).

The other headers of the framework (OpenGL.h, the CGL headers, glu.h
and gliContext.h) are written by hand.
"""
import os
import re
import sys
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "frameworks", "OpenGL.framework", "Headers")
LIBGL = "/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries/libGL.dylib"

VERSIONS = ["GL_VERSION_1_0", "GL_VERSION_1_1", "GL_VERSION_1_2", "GL_VERSION_1_3",
            "GL_VERSION_1_4", "GL_VERSION_1_5"]

# The later versions: libGL of 10.4 exports most of OpenGL 2.0 and
# libGL of 10.5 all of 2.0 and 2.1. gl.h declares the functions that
# libGL exports.
LATER_VERSIONS = ["GL_VERSION_2_0", "GL_VERSION_2_1"]

# Extensions of Apple and ATI that the registry does not have: the name,
# the enums and the prototypes.
EXTRA = [
    ("GL_APPLE_flush_render", [],
     ["void glFlushRenderAPPLE(void)", "void glFinishRenderAPPLE(void)", "void glSwapAPPLE(void)"]),
    ("GL_ATI_blend_equation_separate", [("GL_ALPHA_BLEND_EQUATION_ATI", "0x883D")],
     ["void glBlendEquationSeparateATI(GLenum equationRGB, GLenum equationAlpha)"]),
    ("GL_ATIX_pn_triangles", [],
     ["void glPNTrianglesiATIX(GLenum pname, GLint param)",
      "void glPNTrianglesfATIX(GLenum pname, GLfloat param)"]),
]

# The value of MAC_OS_X_VERSION_MAX_ALLOWED for each release.
RELEASE_VALUE = {"10.4": None, "10.5": "1050", "10.6": "1060", "10.7": "1070"}

# The releases of OpenGL 3.2 (gl3.h).
GL3_VERSIONS = ["GL_VERSION_1_0", "GL_VERSION_1_1", "GL_VERSION_1_2", "GL_VERSION_1_3",
                "GL_VERSION_1_4", "GL_VERSION_1_5", "GL_VERSION_2_0", "GL_VERSION_2_1",
                "GL_VERSION_3_0", "GL_VERSION_3_1", "GL_VERSION_3_2"]

# The versions of OpenGL 4.1 (gl3.h of Mac OS X 10.9).
GL41_VERSIONS = GL3_VERSIONS + ["GL_VERSION_3_3", "GL_VERSION_4_0", "GL_VERSION_4_1"]

# The extensions of gl3ext.h (Mac OS X 10.9). The core profile of the
# OpenGL framework has them, and OpenGL 4.1 does not.
GL3_EXTENSIONS = ["GL_ARB_draw_buffers_blend", "GL_ARB_internalformat_query",
                  "GL_ARB_sample_shading", "GL_ARB_shading_language_include",
                  "GL_ARB_texture_storage"]

# Extensions without functions that the renderers of 10.4 have.
ENUM_ONLY = ["GL_ARB_depth_texture", "GL_ARB_fragment_program_shadow", "GL_ARB_point_sprite",
             "GL_ARB_shading_language_100", "GL_ARB_shadow", "GL_ARB_texture_border_clamp",
             "GL_ARB_texture_cube_map", "GL_ARB_texture_env_add", "GL_ARB_texture_env_combine",
             "GL_ARB_texture_env_crossbar", "GL_ARB_texture_env_dot3", "GL_ARB_texture_mirrored_repeat",
             "GL_ARB_texture_non_power_of_two", "GL_ARB_texture_rectangle", "GL_APPLE_client_storage",
             "GL_APPLE_packed_pixels", "GL_APPLE_specular_vector", "GL_APPLE_transform_hint",
             "GL_APPLE_ycbcr_422", "GL_EXT_abgr", "GL_EXT_bgra", "GL_EXT_clip_volume_hint",
             "GL_EXT_packed_pixels", "GL_EXT_rescale_normal", "GL_EXT_separate_specular_color",
             "GL_EXT_shadow_funcs", "GL_EXT_stencil_wrap", "GL_EXT_texture_compression_s3tc",
             "GL_EXT_texture_env_add", "GL_EXT_texture_filter_anisotropic", "GL_EXT_texture_lod_bias",
             "GL_EXT_texture_rectangle", "GL_NV_blend_square", "GL_NV_texgen_reflection",
             "GL_SGIS_generate_mipmap", "GL_SGIS_texture_edge_clamp", "GL_SGIS_texture_lod"]

# Names that the gl.h of the time had and that the registry no longer
# puts in a feature.
OLD_ENUMS = {"GL_LOGIC_OP": "0x0BF1", "GL_TEXTURE_COMPONENTS": "0x1003"}

# The types of gl.h. On Mac OS X 10.0 to 10.5 for 32-bit processors,
# the 32-bit integer types are long, as in Apple's headers of the time.
GL_TYPES = """
typedef unsigned long GLenum;
typedef unsigned char GLboolean;
typedef unsigned long GLbitfield;
typedef signed char GLbyte;
typedef short GLshort;
typedef long GLint;
typedef long GLsizei;
typedef unsigned char GLubyte;
typedef unsigned short GLushort;
typedef unsigned long GLuint;
typedef float GLfloat;
typedef float GLclampf;
typedef double GLdouble;
typedef double GLclampd;
typedef void GLvoid;
typedef char GLchar;
typedef long GLintptr;
typedef long GLsizeiptr;
"""

GLEXT_TYPES = """
typedef char GLcharARB;
typedef unsigned long GLhandleARB;
typedef long GLintptrARB;
typedef long GLsizeiptrARB;
typedef unsigned short GLhalfARB;
typedef long long GLint64EXT;
typedef unsigned long long GLuint64EXT;
typedef long long GLint64;
typedef unsigned long long GLuint64;
typedef struct __GLsync *GLsync;
"""

# The base types of gl3.h. On 10.6 and 10.7, tools/lp64-headers.py
# moves the base types of gl.h to OpenGL/gltypes.h (int types on LP64),
# which OpenGL.h includes. gl3.h declares the same types when that header
# was not included.
GL3_BASE_TYPES = ("\n#ifndef __gltypes_h_\n#if __LP64__"
                  + re.sub(r"^(typedef (?:unsigned )?)long (GL(?!intptr|sizeiptr)\w+;)",
                           r"\1int \2", GL_TYPES, flags=re.M).rstrip()
                  + "\n#else" + GL_TYPES.rstrip() + "\n#endif\n#endif")

# The types of gl3.h that gl.h does not have.
GL3_TYPES = """
typedef unsigned short GLhalf;
typedef long long GLint64;
typedef unsigned long long GLuint64;
typedef struct __GLsync *GLsync;
"""

KNOWN_TYPES = set(re.findall(r"\b(GL\w+);", GL_TYPES + GLEXT_TYPES))

HEAD = """\
/*
 * {name}: {what}
 * Part of clang-retro macosx-sdk.
 *
 * Generated by tools/gen-gl.py from the Khronos OpenGL API registry
 * (gl.xml, Copyright 2013-2026 The Khronos Group Inc.,
 * SPDX-License-Identifier: Apache-2.0) and the exports of libGL of
 * Mac OS X 10.4 to 10.7. Do not edit.
 */
"""


def text_of(elem):
    """Return the text of an XML element and of its children."""
    out = elem.text or ""
    for c in elem:
        out += "" if c.tag == "apientry" else text_of(c)
        out += c.tail or ""
    return out


def load(path):
    """Read gl.xml: return its enums, its commands and its features and
    extensions, each by name."""
    reg = ET.parse(path).getroot()
    enums = {}
    for group in reg.findall("enums"):
        for e in group.findall("enum"):
            if e.get("api") not in (None, "gl"):
                continue
            enums.setdefault(e.get("name"), e.get("value"))
    commands = {}
    for c in reg.find("commands").findall("command"):
        proto = c.find("proto")
        name = proto.find("name").text
        ret = text_of(proto).strip()
        ret = ret[:ret.rfind(name)].strip()
        params = []
        for p in c.findall("param"):
            pname = p.find("name").text
            ptext = " ".join(text_of(p).split())
            params.append((ptext, pname))
        commands[name] = (ret, params)
    parts = {}
    for f in reg.findall("feature"):
        if f.get("api") == "gl":
            parts[f.get("name")] = f
    for e in reg.find("extensions").findall("extension"):
        parts[e.get("name")] = e
    return enums, commands, parts


def exported_in(release, arch):
    """Return the names of the functions that libGL of RELEASE exports
    for the processor ARCH."""
    names, inlib = set(), False
    with open(os.path.join(ROOT, "exports", release, arch + ".exports")) as f:
        for line in f:
            if line.startswith("library "):
                inlib = line.split()[1] == LIBGL
            elif inlib and line.startswith("T _"):
                names.add(line[3:].strip())
    return names


def exported():
    """Return a dict: the name of each function that libGL of 10.4 to 10.7
    exports -> the first release that exports it. The function must be
    exported for each processor of the release (ppc and i386 for 10.5,
    i386 and x86_64 for 10.6 and 10.7)."""
    first = dict.fromkeys(exported_in("10.4", "ppc"), "10.4")
    for rel, archs in (("10.5", ("ppc", "i386")), ("10.6", ("i386", "x86_64")),
                       ("10.7", ("i386", "x86_64"))):
        for n in exported_in(rel, archs[0]) & exported_in(rel, archs[1]):
            first.setdefault(n, rel)
    return first


def exported_109():
    """Return the names of the functions that libGL of 10.9 exports for
    i386 and x86_64."""
    return exported_in("10.9", "i386") & exported_in("10.9", "x86_64")


def required_core(parts, versions):
    """Return the enums and the commands of the core profile of the last
    of VERSIONS: what the versions require, less what the core profile
    removes."""
    es, cs, gone = [], [], set()
    for v in versions:
        for req in parts[v].findall("require"):
            if req.get("api") not in (None, "gl") or req.get("profile") not in (None, "core"):
                continue
            es += [e.get("name") for e in req.findall("enum")]
            cs += [c.get("name") for c in req.findall("command")]
        for rem in parts[v].findall("remove"):
            if rem.get("profile") in (None, "core"):
                gone |= {x.get("name") for x in rem}
    return ([e for e in dict.fromkeys(es) if e not in gone],
            [c for c in dict.fromkeys(cs) if c not in gone])


def required(part):
    """Return the enums and the commands of a feature or extension, for the
    compatibility profile of desktop OpenGL."""
    es, cs = [], []
    for req in part.findall("require"):
        if req.get("api") not in (None, "gl"):
            continue
        if req.get("profile") not in (None, "compatibility"):
            continue
        es += [e.get("name") for e in req.findall("enum")]
        cs += [c.get("name") for c in req.findall("command")]
    return es, cs


def types_known(cmd):
    """Return True when every GL type of the command CMD is in gl.h or
    glext.h."""
    ret, params = cmd
    text = " ".join([ret] + [p[0] for p in params])
    return all(t in KNOWN_TYPES for t in re.findall(r"\bGL\w+\b", text))


def proto(cmd, params):
    """Return the parameter list of the prototype of the command CMD."""
    return ", ".join(p[0] for p in params) or "void"


def guarded(out, release, lines):
    """Append LINES to OUT, in a block for MAC_OS_X_VERSION_MAX_ALLOWED
    when the first release RELEASE needs one."""
    if not lines:
        return
    value = RELEASE_VALUE[release]
    if value:
        out.append("#if MAC_OS_X_VERSION_MAX_ALLOWED >= %s" % value)
    out.extend(lines)
    if value:
        out.append("#endif")


def emit(out, names, enums, commands, parts, seen_e, seen_c, pfn, have=None):
    """Write the #defines and prototypes of the features or extensions in
    NAMES to OUT, each name once. HAVE is None, or the dict of exported(),
    then only the exported functions are written, each in the block of
    its first release."""
    for pn in names:
        es, cs = required(parts[pn])
        # An extension that only libGL of 10.6 or later exports is in a
        # block of its first release, with its enums.
        late = None
        if have is not None and pn not in ENUM_ONLY:
            rels = {have[c] for c in cs if c in have}
            if rels and min(rels) not in ("10.4", "10.5"):
                late = RELEASE_VALUE[min(rels)]
        if late:
            out.append("\n#if MAC_OS_X_VERSION_MAX_ALLOWED >= %s" % late)
        out.append("\n#ifndef %s\n#define %s 1" % (pn, pn))
        if have is not None and not all(c in have for c in cs):
            out.append("/* libGL does not export all functions of %s. */" % pn)
        for e in es:
            if e in seen_e or e not in enums:
                continue
            seen_e.add(e)
            out.append("#define %s %s" % (e, enums[e]))
        if have is not None:
            cs = [c for c in cs if c in have]
        for rel in (["10.4"] if have is None else sorted(RELEASE_VALUE)):
            lines = []
            mine = [c for c in cs if have is None or have[c] == rel]
            for c in mine:
                if c in seen_c:
                    continue
                seen_c.add(c)
                ret, params = commands[c]
                lines.append("extern %s %s(%s);" % (ret, c, proto(c, params)))
            if pfn:
                for c in mine:
                    ret, params = commands[c]
                    lines.append("typedef %s (*PFN%sPROC)(%s);" % (ret, c.upper(), proto(c, params)))
            if late and rel != "10.4" and RELEASE_VALUE[rel] <= late:
                out.extend(lines)
            else:
                guarded(out, rel, lines)
        out.append("#endif /* %s */" % pn)
        if late:
            out.append("#endif")


def emit_extra(out, have, seen_c):
    """Write the extensions of EXTRA whose functions libGL exports to OUT."""
    for pn, es, protos in EXTRA:
        names = [re.search(r"(\w+)\(", p).group(1) for p in protos]
        if not all(n in have for n in names):
            sys.exit("libGL does not export the functions of %s" % pn)
        out.append("\n#ifndef %s\n#define %s 1" % (pn, pn))
        for e, v in es:
            out.append("#define %s %s" % (e, v))
        for p, n in zip(protos, names):
            seen_c.add(n)
            out.append("extern %s;" % p)
        for p, n in zip(protos, names):
            ret, args = p.split(n, 1)
            out.append("typedef %s(*PFN%sPROC)%s;" % (ret, n.upper(), args))
        out.append("#endif /* %s */" % pn)


def snake(name):
    """Return the field name of the dispatch table for the function NAME:
    glTexImage2D gives tex_image2D."""
    s = name[2].lower() + name[3:]
    return re.sub(r"(?<=[a-z])([A-Z])", lambda m: "_" + m.group(1).lower(), s)


def write(name, lines):
    """Write the lines LINES to the header NAME."""
    with open(os.path.join(OUT, name), "w") as f:
        f.write("\n".join(lines))


def main():
    """Read gl.xml and the exports, and write the headers."""
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    enums, commands, parts = load(sys.argv[1])
    have = exported()
    os.makedirs(OUT, exist_ok=True)

    for v in VERSIONS:
        missing = [c for c in required(parts[v])[1] if c not in have]
        if missing:
            sys.exit("libGL of 10.4 does not export %s of %s" % (missing[0], v))
    seen_e, seen_c = set(), set()
    gl = [HEAD.format(name="gl.h", what="OpenGL 1.0 to 2.1, as the OpenGL framework of Mac OS X\n"
                      " * 10.4 and 10.5 exports it."),
          "#ifndef __gl_h_\n#define __gl_h_",
          "\n#include <AvailabilityMacros.h>",
          "\n#ifdef __cplusplus\nextern \"C\" {\n#endif",
          GL_TYPES.rstrip()]
    emit(gl, VERSIONS, enums, commands, parts, seen_e, seen_c, False)
    emit(gl, LATER_VERSIONS, enums, commands, parts, seen_e, seen_c, False, have)
    gl.append("\n/* Old names that the gl.h of the time had. */")
    for k, v in OLD_ENUMS.items():
        gl.append("#ifndef %s\n#define %s %s\n#endif" % (k, k, v))
    gl.append("\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* __gl_h_ */\n")
    write("gl.h", gl)

    exts = []
    for name, part in parts.items():
        if not name.startswith("GL_") or name.startswith("GL_VERSION_"):
            continue
        if part.tag != "extension" or "gl" not in (part.get("supported") or "").split("|"):
            continue
        cs = required(part)[1]
        got = [c for c in cs if c in have]
        if name in ENUM_ONLY or (got and 2 * len(got) >= len(cs) and
                                 all(types_known(commands[c]) for c in cs)):
            exts.append(name)
    ext = [HEAD.format(name="glext.h", what="the OpenGL extensions whose functions the OpenGL\n"
                       " * framework of Mac OS X 10.4 and 10.5 exports. glGetString(GL_EXTENSIONS)\n"
                       " * tells which ones the renderer has."),
           "#ifndef __glext_h_\n#define __glext_h_",
           "\n#include <OpenGL/gl.h>",
           "\n#ifdef __cplusplus\nextern \"C\" {\n#endif",
           GLEXT_TYPES.rstrip(),
           "\n#define GL_GLEXT_VERSION 1"]
    emit(ext, sorted(exts), enums, commands, parts, seen_e, seen_c, True, have)
    emit_extra(ext, have, seen_c)
    ext.append("\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* __glext_h_ */\n")
    write("glext.h", ext)

    es3, cs3 = required_core(parts, GL3_VERSIONS)
    gl3 = [HEAD.format(name="gl3.h", what="the core profile of OpenGL 3.2, as the OpenGL framework\n"
                       " * of Mac OS X 10.7 exports it. Include gl3.h or gl.h, not both."),
           "#ifndef __gl3_h_\n#define __gl3_h_",
           "\n#include <AvailabilityMacros.h>\n#include <stdint.h>",
           "\n#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070",
           GL3_BASE_TYPES,
           "\n#ifdef __cplusplus\nextern \"C\" {\n#endif",
           GL3_TYPES.rstrip(), "\n#define GL_VERSION_3_2 1", ""]
    for e in es3:
        if e in enums:
            gl3.append("#define %s %s" % (e, enums[e]))
    gl3.append("")
    n3 = 0
    for c in cs3:
        if c in have:
            ret, params = commands[c]
            gl3.append("extern %s %s(%s);" % (ret, c, proto(c, params)))
            n3 += 1
    # OpenGL 3.3 to 4.1 (Mac OS X 10.9): what the core profile of 4.1
    # adds to that of 3.2.
    have9 = exported_109()
    es41, cs41 = required_core(parts, GL41_VERSIONS)
    gl3.append("\n#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090")
    gl3.append("#define GL_VERSION_3_3 1\n#define GL_VERSION_4_0 1\n#define GL_VERSION_4_1 1")
    for e in es41:
        if e in enums and e not in es3:
            gl3.append("#define %s %s" % (e, enums[e]))
    gl3.append("")
    n41 = 0
    for c in cs41:
        if c not in cs3 and c in have9:
            ret, params = commands[c]
            gl3.append("extern %s %s(%s);" % (ret, c, proto(c, params)))
            n41 += 1
    gl3.append("#endif /* >= 1090 */")
    gl3.append("\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* >= 1070 */\n\n#endif /* __gl3_h_ */\n")
    write("gl3.h", gl3)

    ext3 = [HEAD.format(name="gl3ext.h", what="the ARB extensions of the core profile that the OpenGL\n"
                        " * framework of Mac OS X 10.9 exports. Include it after gl3.h."),
            "#ifndef __gl3ext_h_\n#define __gl3ext_h_",
            "\n#include <OpenGL/gl3.h>",
            "\n#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090",
            "\n#ifdef __cplusplus\nextern \"C\" {\n#endif"]
    done_e = set(es41)
    for pn in GL3_EXTENSIONS:
        es, cs = required(parts[pn])
        ext3.append("\n#ifndef %s\n#define %s 1" % (pn, pn))
        for e in es:
            if e in enums and e not in done_e:
                done_e.add(e)
                ext3.append("#define %s %s" % (e, enums[e]))
        for c in cs:
            if c in have9 and c not in cs41:
                ret, params = commands[c]
                ext3.append("extern %s %s(%s);" % (ret, c, proto(c, params)))
        ext3.append("#endif /* %s */" % pn)
    ext3.append("\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* >= 1090 */\n\n#endif /* __gl3ext_h_ */\n")
    write("gl3ext.h", ext3)

    old = []
    for v in VERSIONS[:2]:
        old += required(parts[v])[1]
    rows = []
    for c in sorted(set(old), key=snake):
        ret, params = commands[c]
        args = ", ".join(["GLIContext ctx"] + [p[0] for p in params])
        rows.append("\t%s (*%s)(%s);" % (ret, snake(c), args))
    disp = [HEAD.format(name="gliDispatch.h", what="the table of the OpenGL functions of a renderer."),
            "#ifndef _GLIDISPATCH_H\n#define _GLIDISPATCH_H",
            "\n#include <OpenGL/gl.h>\n#include <OpenGL/gliContext.h>",
            "\n#ifdef __cplusplus\nextern \"C\" {\n#endif",
            "\n/* The functions of OpenGL 1.0 and 1.1, by the names of their fields\n"
            " * in alphabetical order. The table of the system goes on with the\n"
            " * functions of later versions and of the extensions; this header does\n"
            " * not declare them, so the size of this structure is not the size of\n"
            " * the table. Use a pointer to the table of a context only. */",
            "typedef struct __GLIFunctionDispatchRec {"] + rows + [
            "} GLIFunctionDispatch;",
            "\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* _GLIDISPATCH_H */\n"]
    write("gliDispatch.h", disp)
    print("gl.h: %d functions; glext.h: %d extensions; gl3.h: %d + %d functions; "
          "gliDispatch.h: %d entries" % (len(seen_c), len(exts), n3, n41, len(rows)))


if __name__ == "__main__":
    main()
