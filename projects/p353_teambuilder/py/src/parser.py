"""Token and value parsing helpers for the TeamBuilder CLI."""

ROLES = ("FWD", "MID", "DEF", "GK")
ROLE_WEIGHT = {"FWD": 3, "MID": 2, "DEF": 2, "GK": 3}
MAX_NAME = 16


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(tok, lo, hi):
    """Parse a non-negative decimal integer inside [lo, hi], else None."""
    if tok is None or tok == "":
        return None
    start = 0
    if tok[0] == "-":
        return None
    if tok[0] == "+":
        start = 1
        if len(tok) == 1:
            return None
    digits = len(tok) - start
    if digits < 1 or digits > 9:
        return None
    for index in range(start, len(tok)):
        ch = tok[index]
        if ch < "0" or ch > "9":
            return None
    value = int(tok[start:])
    if value < lo or value > hi:
        return None
    return value


def parse_pair(args, lo, hi):
    """Parse exactly two bounded integers, returning a tuple or None."""
    if len(args) != 2:
        return None
    first = parse_int(args[0], lo, hi)
    if first is None:
        return None
    second = parse_int(args[1], lo, hi)
    if second is None:
        return None
    return (first, second)


def is_role(tok):
    return tok in ROLES


def is_name(tok):
    if tok is None:
        return False
    if len(tok) < 1 or len(tok) > MAX_NAME:
        return False
    for ch in tok:
        if ch.isalnum() or ch == "_":
            continue
        return False
    return True


def clamp(value, lo, hi):
    if value < lo:
        return lo
    if value > hi:
        return hi
    return value
