"""Line tokenizer and numeric argument validation helpers."""


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse a signed base-10 integer strictly, returning None on failure."""
    if tok is None:
        return None
    text = tok.strip()
    if not text:
        return None
    i = 0
    if text[0] == "-":
        i = 1
    if i >= len(text):
        return None
    while i < len(text):
        ch = text[i]
        if ch < "0" or ch > "9":
            return None
        i += 1
    return int(text)


def parse_positive(tok):
    """Parse an integer that must be strictly greater than zero."""
    val = parse_int(tok)
    if val is None or val <= 0:
        return None
    return val


def parse_non_negative(tok):
    """Parse an integer that must be zero or greater."""
    val = parse_int(tok)
    if val is None or val < 0:
        return None
    return val


def parse_bounds(tok, low, high):
    """Parse an integer constrained to the inclusive range [low, high]."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < low or val > high:
        return None
    return val


def arg_count(tokens, expected):
    """True when the token list carries exactly the expected arity."""
    return len(tokens) == expected


def clamp(value, low, high):
    """Clamp an integer into the inclusive band without float math."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def name_ok(tok):
    """Client names are single alphanumeric-ish tokens of bounded length."""
    if tok is None:
        return False
    if len(tok) < 1 or len(tok) > 24:
        return False
    for ch in tok:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True
