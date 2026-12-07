"""Line tokenizer and scalar validators for the Calculator+ engine."""

LIMIT = 1000000000
NAME_MAX = 16
MAX_POW = 12


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_comment(tokens):
    if not tokens:
        return True
    return tokens[0].startswith("#")


def is_name(tok):
    """A variable name starts with a letter and holds word characters."""
    if len(tok) == 0 or len(tok) > NAME_MAX:
        return False
    first = tok[0]
    if not (first.isalpha() and first.isascii()):
        return False
    for ch in tok[1:]:
        if not (ch.isalnum() or ch == "_"):
            return False
        if not ch.isascii():
            return False
    return True


def parse_int(tok):
    """Parse an optionally signed decimal literal. Returns (ok, value)."""
    if len(tok) == 0:
        return (False, 0)
    idx = 0
    sign = 1
    if tok[0] == "+" or tok[0] == "-":
        if tok[0] == "-":
            sign = -1
        idx = 1
    if idx >= len(tok):
        return (False, 0)
    digits = tok[idx:]
    if not digits.isdigit():
        return (False, 0)
    value = int(digits) * sign
    if value > LIMIT or value < -LIMIT:
        return (False, value)
    return (True, value)


def trunc_div(a, b):
    """Divide toward zero so Python matches C/JS integer division."""
    if b == 0:
        return 0
    neg = (a < 0) != (b < 0)
    q = abs(a) // abs(b)
    if neg and q != 0:
        return -q
    return q


def op_code(tok):
    """Map a textual operator to its canonical code, or None."""
    ops = {
        "ADD": "ADD", "SUB": "SUB", "MUL": "MUL", "DIV": "DIV",
        "MOD": "MOD", "POW": "POW", "PCT": "PCT",
    }
    return ops.get(tok.upper())


def parse_bound(tok, low, high):
    """Parse a bounded unsigned counter such as a histogram length."""
    ok, value = parse_int(tok)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, value)
    return (True, value)


def in_range(value, low, high):
    return low <= value <= high
