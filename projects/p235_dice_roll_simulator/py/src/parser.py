"""Line tokenization plus strict integer argument parsing."""


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.split()


def parse_int(tok):
    """Parse an optionally signed decimal token; None when malformed."""
    if tok is None or len(tok) == 0:
        return None
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0:
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 2147483647:
            return None
    return sign * value


def parse_nonneg(tok):
    """Parse a token that must be >= 0, otherwise None."""
    val = parse_int(tok)
    if val is None or val < 0:
        return None
    return val


def parse_range(tok, lo, hi):
    """Parse an integer constrained to the inclusive [lo, hi] window."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < lo or val > hi:
        return None
    return val


def arity(tokens, expected):
    """True when the token count matches the command arity exactly."""
    return len(tokens) == expected


def fail(code):
    """Render a protocol error line for the given short code."""
    return "ERR " + code
