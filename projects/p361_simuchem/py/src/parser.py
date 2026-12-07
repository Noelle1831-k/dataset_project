"""Line tokenizing and strict numeric parsing helpers."""

MAX_SPECIES = 64
MAX_RUNS = 512


def tokenize(line):
    """Split a raw line on whitespace, returning a list of tokens."""
    return line.split()


def is_space_line(line):
    """True when the line contains no visible characters."""
    if line is None:
        return True
    stripped = line.strip()
    return len(stripped) == 0


def parse_int(tok):
    """Parse a signed decimal integer, rejecting junk and empty tokens."""
    if tok is None:
        return None
    text = tok.strip()
    if len(text) == 0:
        return None
    idx = 0
    if text[0] == "-" or text[0] == "+":
        idx = 1
        if len(text) == 1:
            return None
    for k in range(idx, len(text)):
        ch = text[k]
        if ch < "0" or ch > "9":
            return None
    return int(text)


def parse_uint(tok):
    """Parse an integer and require it to be non-negative."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < 0:
        return None
    return val


def parse_bounded(tok, low, high):
    """Parse an integer constrained to the inclusive range [low, high]."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < low or val > high:
        return None
    return val


def valid_id(tok):
    """Chemical species identifier: 1..16 lowercase letters/digits, letter first."""
    if tok is None:
        return False
    n = len(tok)
    if n < 1 or n > 16:
        return False
    head = tok[0]
    if head < "a" or head > "z":
        return False
    for k in range(1, n):
        ch = tok[k]
        if (ch >= "a" and ch <= "z") or (ch >= "0" and ch <= "9"):
            continue
        return False
    return True


def parse_verdict(tok):
    """Map a verdict filter token to its canonical spelling."""
    if tok is None:
        return None
    upper = tok.upper()
    if upper == "EXERGIC":
        return "EXERGIC"
    if upper == "ENDERGIC":
        return "ENDERGIC"
    if upper == "NEUTRAL":
        return "NEUTRAL"
    return None


def parse_key(tok):
    """Ranking key normalization."""
    if tok is None:
        return None
    upper = tok.upper()
    if upper in ("RATE", "YIELD", "ACTIVATION", "DELTA"):
        return upper
    return None
