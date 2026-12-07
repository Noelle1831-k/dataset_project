"""Line tokenizer plus strict identifier and integer argument validation."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
NAME_CHARS = ID_CHARS + "."


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def _chars_ok(tok, allowed):
    if len(tok) == 0:
        return False
    for ch in tok:
        if ch not in allowed:
            return False
    return True


def valid_id(tok):
    """Identifier: 1..32 chars, no spaces."""
    if len(tok) < 1 or len(tok) > 32:
        return False
    return _chars_ok(tok, ID_CHARS)


def valid_name(tok):
    """Display name: 1..40 chars, dots allowed."""
    if len(tok) < 1 or len(tok) > 40:
        return False
    return _chars_ok(tok, NAME_CHARS)


def parse_int(tok, lo, hi):
    """Return (status, value); status is OK, BAD_ARGS or RANGE."""
    if len(tok) == 0:
        return "BAD_ARGS", 0
    idx = 0
    sign = 1
    first = tok[0]
    if first == "-":
        sign = -1
        idx = 1
    elif first == "+":
        idx = 1
    digits = tok[idx:]
    if len(digits) == 0 or len(digits) > 9:
        if len(digits) > 9 and digits.isdigit():
            return "RANGE", 0
        return "BAD_ARGS", 0
    for ch in digits:
        if ch < "0" or ch > "9":
            return "BAD_ARGS", 0
    value = sign * int(digits)
    if value < lo or value > hi:
        return "RANGE", 0
    return "OK", value


def need_args(tokens, count):
    """Protocol arity check: exact token count."""
    if len(tokens) != count:
        return False
    return True
