"""Line tokenizer and validation helpers for Breakneck Racer."""

ID_MAX = 24
IDENT_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_ident(tok):
    """Return True when the token is a well formed identifier."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > ID_MAX:
        return False
    for ch in tok:
        if ch not in IDENT_CHARS:
            return False
    return True


def to_int(tok):
    """Parse a strictly signed decimal integer, returning None on failure."""
    if tok is None or len(tok) == 0:
        return None
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0 or len(body) > 9:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    if body != "0" and body[0] == "0":
        return None
    return sign * int(body)


def parse_uint(tok, low, high):
    """Parse an unsigned integer bounded by [low, high]; None if invalid."""
    val = to_int(tok)
    if val is None:
        return None
    if val < low or val > high:
        return None
    return val


def parse_command(tokens):
    """Collapse tokens into (name, payload) or (None, reason)."""
    if not tokens:
        return None, "ARG"
    name = tokens[0].upper()
    return name, tokens[1:]
