"""Line tokenizer and argument validation helpers for the ninja mission engine."""

MAX_ID_LEN = 8
MAX_TILES = 100000
MAX_ENERGY = 1000
MAX_STEPS = 1000
MAX_REACH = 3
MAX_PRI = 5
MAX_ARMOR = 100


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_int(tok):
    """Strict decimal integer check with an optional single leading sign."""
    if tok is None or len(tok) == 0:
        return False
    start = 0
    first = tok[0]
    if first == "+" or first == "-":
        start = 1
    if start >= len(tok):
        return False
    i = start
    while i < len(tok):
        code = ord(tok[i])
        if code < 48 or code > 57:
            return False
        i += 1
    return True


def parse_int(tok):
    """Accumulate digits manually so behaviour matches the C/C++ ports."""
    neg = False
    i = 0
    if tok[0] == "+":
        i = 1
    elif tok[0] == "-":
        neg = True
        i = 1
    value = 0
    while i < len(tok):
        value = value * 10 + (ord(tok[i]) - 48)
        i += 1
    if neg:
        return -value
    return value


def bounded_int(tok, lo, hi):
    """Return an int inside [lo, hi] or None when the token is illegal."""
    if not is_int(tok):
        return None
    value = parse_int(tok)
    if value < lo or value > hi:
        return None
    return value


def valid_id(tok):
    """Identifiers are short ASCII alphanumeric names with underscores."""
    if tok is None or len(tok) == 0 or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        code = ord(ch)
        is_digit = 48 <= code <= 57
        is_upper = 65 <= code <= 90
        is_lower = 97 <= code <= 122
        if not (is_digit or is_upper or is_lower or ch == "_"):
            return False
    return True


def parse_cmd(line):
    """Return (uppercase verb, argument list) or None for a blank line."""
    toks = tokenize(line)
    if len(toks) == 0:
        return None
    return toks[0].upper(), toks[1:]


def arg_count(args, expected):
    """Uniform arity guard used by every dispatch arm."""
    return len(args) == expected
