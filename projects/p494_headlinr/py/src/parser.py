"""Line tokenization and strict scalar parsing helpers for Headlinr."""

TOKEN_OK = 1
TOKEN_BAD = 0
MAX_WORDS = 1000
MAX_SCORE = 100
MAX_WEIGHT = 9


def split_line(line):
    """Return whitespace-separated tokens of a raw protocol line."""
    return line.rstrip("\r\n").split()


def is_ident(tok):
    """Identifier grammar: 1..32 chars of [A-Za-z0-9_]."""
    if tok is None:
        return False
    n = len(tok)
    if n < 1 or n > 32:
        return False
    for ch in tok:
        if ch.isalpha() and ch.isascii():
            continue
        if ch.isdigit() and ch.isascii():
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_uint(tok, lo, hi):
    """Parse a strictly non-negative decimal integer inside [lo, hi]."""
    if not tok:
        return None
    if len(tok) > 9:
        return None
    for ch in tok:
        if ch < "0" or ch > "9":
            return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def parse_flag(tok):
    """Parse a boolean flag written as 0 or 1."""
    if tok == "0":
        return 0
    if tok == "1":
        return 1
    return None


def parse_upper(tok):
    """Uppercase a command keyword, rejecting empty tokens."""
    if not tok:
        return ""
    return tok.upper()


def require_count(tokens, minimum, maximum):
    """Check argument-count bounds for a command line."""
    n = len(tokens)
    if n < minimum:
        return False
    if maximum > 0 and n > maximum:
        return False
    return True
