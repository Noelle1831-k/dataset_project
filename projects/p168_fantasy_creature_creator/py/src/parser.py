"""Tokenising and lexical validation for the creature workshop protocol."""

SLOTS = ("head", "body", "wings", "tail")
COLORS = ("red", "blue", "green", "violet", "gold", "silver")
PATTERNS = ("plain", "striped", "spotted", "swirl")
METRICS = ("power", "agility", "charm", "cost", "total")


def tokenize(line):
    """Split a raw command line into whitespace separated tokens."""
    return line.strip().split()


def parse_uint(tok):
    """Return a non-negative integer, or None when the token is not digits."""
    if tok is None or tok == "":
        return None
    for ch in tok:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def valid_id(tok):
    if tok is None or len(tok) < 1 or len(tok) > 16:
        return False
    if tok[0] == "_":
        return False
    for ch in tok:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def valid_name(tok):
    if tok is None or len(tok) < 1 or len(tok) > 12:
        return False
    for ch in tok:
        if not ("A" <= ch <= "Z" or "a" <= ch <= "z"
                or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def parse_part_checked(tok):
    """Return (name, quality, error-code) for a `part:quality` token."""
    if tok is None or ":" not in tok:
        return None, 0, "DOMAIN"
    name, _, raw = tok.rpartition(":")
    if not valid_name(name):
        return None, 0, "DOMAIN"
    quality = parse_uint(raw)
    if quality is None:
        return None, 0, "INT"
    if quality < 1 or quality > 100:
        return None, quality, "RANGE"
    return name, quality, None


def slot_index(tok):
    for i in range(len(SLOTS)):
        if SLOTS[i] == tok:
            return i
    return -1


def color_index(tok):
    for i in range(len(COLORS)):
        if COLORS[i] == tok:
            return i
    return -1


def pattern_index(tok):
    for i in range(len(PATTERNS)):
        if PATTERNS[i] == tok:
            return i
    return -1


def metric_index(tok):
    for i in range(len(METRICS)):
        if METRICS[i] == tok:
            return i
    return -1


def in_range(value, lo, hi):
    if value is None:
        return False
    return lo <= value <= hi
