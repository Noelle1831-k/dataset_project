"""Line tokenizer and argument validators for the Number Mystery engine."""

MAX_ID_LEN = 16
MAX_DIGITS = 15
DIGITS = "0123456789"
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
GEN_RULES = ("LIN", "ALT", "GEO", "FIB")
OPS = ("SUM", "PRODX", "MAXGAP", "CNTEVEN")
FILTERS = ("ALL", "SOLVED", "UNSOLVED", "LIN", "ALT", "GEO", "FIB")


def tokenize(line):
    """Split a raw input line on ASCII whitespace, returning [] for blanks."""
    text = line.strip()
    if len(text) == 0:
        return []
    return text.split()


def parse_int(tok):
    """Parse a signed decimal integer token; None when the token is malformed."""
    if tok is None or len(tok) == 0:
        return None
    body = tok[1:] if tok[0] in "+-" else tok
    if len(body) == 0 or len(body) > MAX_DIGITS:
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    value = int(body)
    if tok[0] == "-":
        value = -value
    return value


def parse_range(tok, lo, hi):
    """Parse an integer constrained to the inclusive range [lo, hi]."""
    value = parse_int(tok)
    if value is None or value < lo or value > hi:
        return None
    return value


def parse_id(tok):
    """Normalise a level identifier to upper-case ASCII, rejecting odd tokens."""
    if tok is None or len(tok) == 0 or len(tok) > MAX_ID_LEN:
        return None
    for ch in tok:
        if ch not in ID_CHARS:
            return None
    return tok.upper()


def parse_rule(tok, allowed):
    """Upper-case and validate a token against an allowed keyword tuple."""
    if tok is None:
        return None
    probe = tok.upper()
    for name in allowed:
        if probe == name:
            return name
    return None
