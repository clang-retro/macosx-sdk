"""Remove the conditional blocks of C headers for undefined macros.

This is a small version of unifdef(1) that resolves only simple
conditions: "#ifdef X", "#ifndef X", "#if X", "#if defined(X)" and
"#if !defined(X)", where X is a macro of the given set. It keeps other
conditions as they are, as the unifdef of the Darwin build did.
"""

import re

_COND = re.compile(r"^\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)$")


def _simple(expr, undefined, defined):
    """Return True or False for EXPR when it is simple, else None."""
    e = re.sub(r"/\*.*?\*/", "", expr).strip()
    e = re.sub(r"//.*$", "", e).strip()
    neg = False
    m = re.fullmatch(r"!\s*(.*)", e)
    if m:
        neg, e = True, m.group(1).strip()
    m = re.fullmatch(r"defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)|(\w+)", e)
    if not m:
        return None
    name = m.group(1) or m.group(2) or m.group(3)
    if name in undefined:
        value = False
    elif name in defined:
        value = True
    else:
        return None
    return value != neg


def unifdef(text, undefined=(), defined=()):
    """Return TEXT without the blocks that UNDEFINED and DEFINED decide.

    UNDEFINED and DEFINED are sets of macro names. A block whose
    condition does not use only these names stays as it is.
    """
    out = []
    # Each entry: [kind, keep_now, decided_true_already]
    # kind "keep": the directive stays in the output; "drop": resolved.
    stack = []

    def emitting():
        """Return True when the lines at this point go to the output."""
        return all(s[1] for s in stack)

    for line in text.splitlines(keepends=True):
        m = _COND.match(line)
        if not m:
            if emitting():
                out.append(line)
            continue
        kw, rest = m.group(1), m.group(2)
        if kw in ("ifdef", "ifndef", "if"):
            if kw == "ifdef":
                v = _simple(rest, undefined, defined)
            elif kw == "ifndef":
                v = _simple(rest, undefined, defined)
                v = None if v is None else not v
            else:
                v = _simple(rest, undefined, defined)
            if v is None:
                stack.append(["keep", True, False])
                if emitting():
                    out.append(line)
            else:
                stack.append(["drop", v, v])
        elif kw == "elif":
            top = stack[-1]
            if top[0] == "keep":
                if emitting_parent(stack):
                    out.append(line)
            else:
                v = _simple(rest, undefined, defined)
                if top[2]:
                    top[1] = False
                elif v is None:
                    # The block becomes a kept "#if" from here.
                    top[0], top[1] = "keep", True
                    if emitting_parent(stack):
                        out.append(re.sub(r"#\s*elif", "#if", line, count=1))
                else:
                    top[1], top[2] = v, v
        elif kw == "else":
            top = stack[-1]
            if top[0] == "keep":
                if emitting_parent(stack):
                    out.append(line)
            else:
                top[1] = not top[2]
                top[2] = True
        else:  # endif
            top = stack.pop()
            if top[0] == "keep" and emitting():
                out.append(line)
    return "".join(out)


def emitting_parent(stack):
    """Return True when the lines around the innermost block go to the output."""
    return all(s[1] for s in stack[:-1])
