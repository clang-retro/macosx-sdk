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


_TOKEN = re.compile(r"\s*(defined|\|\||&&|!|\(|\)|\w+|.)")


class _Unknown(Exception):
    """The expression has a part that the evaluator does not handle."""


def _evaluate(expr, undefined, defined):
    """Return True, False or None (not known) for the #if expression EXPR.

    The function knows "||", "&&", "!", parentheses, "defined(X)",
    "defined X" and the names of UNDEFINED (false) and DEFINED (true).
    A name of neither set, a function-like macro such as
    __has_attribute(x), a number or another operator makes its operand
    not known. "||" and "&&" are true or false when one known
    operand decides them, as in unifdef(1).
    """
    e = re.sub(r"/\*.*?\*/", " ", expr)
    e = re.sub(r"//.*$", "", e).strip()
    tokens = [t for t in _TOKEN.findall(e) if t.strip()]
    pos = 0

    def peek():
        """Return the next token, or None at the end."""
        return tokens[pos] if pos < len(tokens) else None

    def take():
        """Return the next token and go past it."""
        nonlocal pos
        pos += 1
        return tokens[pos - 1]

    def primary():
        """Parse "!" X, "(" expression ")", defined(X) or a name."""
        t = take() if peek() is not None else None
        if t == "!":
            v = primary()
            return None if v is None else not v
        if t == "(":
            v = disjunction()
            if peek() != ")":
                raise _Unknown()
            take()
            return v
        if t == "defined":
            paren = peek() == "("
            if paren:
                take()
            name = take() if peek() is not None else ""
            if paren:
                if peek() != ")":
                    raise _Unknown()
                take()
            return False if name in undefined else True if name in defined else None
        if t is not None and re.fullmatch(r"\w+", t):
            if peek() == "(":
                # A function-like macro such as __has_attribute(x) is not
                # known. Go past its arguments.
                depth = 0
                while True:
                    a = take()
                    depth += (a == "(") - (a == ")")
                    if depth == 0:
                        break
                return None
            return False if t in undefined else True if t in defined else None
        raise _Unknown()

    def conjunction():
        """Parse operands joined by "&&"."""
        v = primary()
        while peek() == "&&":
            take()
            w = primary()
            v = False if v is False or w is False else (None if v is None or w is None else True)
        return v

    def disjunction():
        """Parse operands joined by "||"."""
        v = conjunction()
        while peek() == "||":
            take()
            w = conjunction()
            v = True if v is True or w is True else (None if v is None or w is None else False)
        return v

    try:
        v = disjunction()
    except (_Unknown, IndexError):
        return None
    return v if pos == len(tokens) else None


def unifdef_expr(text, undefined=(), defined=()):
    """Return TEXT without the branches that UNDEFINED and DEFINED decide.

    Unlike unifdef(), this function evaluates "||", "&&" and "!" (see
    _evaluate) and removes a decided "#elif" branch of a block that
    stays, as unifdef(1) does. The directives that stay are not changed,
    but a kept "#elif" that is true becomes "#else" and the first kept
    branch after removed branches becomes "#if". As in unifdef(1),
    "elif" becomes "if" and two spaces, so that the line keeps its length.
    """
    out = []
    # Each entry: [kept, done, on]. kept: the directives of the block go
    # to the output. done: a branch was true. on: the lines go to the output.
    stack = []

    def parent_on():
        """Return True when the lines around the innermost block go to the output."""
        return all(s[2] for s in stack[:-1])

    def branch(top, v, line, kw):
        """Apply a branch with the value V and the directive LINE to TOP."""
        if top[1] or v is False:
            top[2] = False
            return
        top[2] = True
        if v is True:
            top[1] = True
            if top[0] and parent_on():
                out.append(re.sub(r"(#\s*)\w+.*", r"\1else", line, count=1))
        else:
            if parent_on():
                out.append(line if top[0] or kw == "if" else re.sub(r"(#\s*)elif", r"\1if  ", line, count=1))
            top[0] = True

    for line in text.splitlines(keepends=True):
        m = _COND.match(line)
        if not m:
            if all(s[2] for s in stack):
                out.append(line)
            continue
        kw, rest = m.group(1), m.group(2)
        if kw in ("ifdef", "ifndef", "if"):
            v = _evaluate(("defined " if kw != "if" else "") + rest, undefined, defined)
            if kw == "ifndef" and v is not None:
                v = not v
            stack.append([False, False, False])
            branch(stack[-1], v, line, "if")
        elif kw == "elif":
            branch(stack[-1], _evaluate(rest, undefined, defined), line, "elif")
        elif kw == "else":
            top = stack[-1]
            if top[0] and not top[1]:
                top[1] = top[2] = True
                if parent_on():
                    out.append(line)
            else:
                branch(top, True, line, "else")
        else:  # endif
            top = stack.pop()
            if top[0] and all(s[2] for s in stack):
                out.append(line)
    return "".join(out)
