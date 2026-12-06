"""Tokenizing and validation helpers for the FitnessMentor line protocol."""

MUSCLES = ("push", "pull", "legs", "core", "cardio")
EQUIPS = ("none", "dumbbell", "band", "machine")
GOALS = ("strength", "endurance", "weightloss", "mobility")

ID_LIMIT = 24
NAME_LIMIT = 31
NUM_LIMIT = 9


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.split()


def is_token(value, limit):
    """True when value is a non empty alphanumeric/underscore token."""
    if len(value) == 0 or len(value) > limit:
        return False
    for ch in value:
        low = ch.lower()
        if not ("a" <= low <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def parse_int(token):
    """Parse an optionally signed decimal integer; return None on failure."""
    if len(token) == 0 or len(token) > NUM_LIMIT:
        return None
    body = token
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0 or len(body) > NUM_LIMIT:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def parse_choice(token, choices):
    """Map a token to its index inside a fixed vocabulary, else None."""
    total = len(choices)
    for i in range(total):
        if choices[i] == token:
            return i
    return None


def in_range(value, low, high):
    """Inclusive integer range guard that never accepts None."""
    if value is None:
        return False
    return low <= value <= high


def parse_equip_list(token, equip_index):
    """Turn `dumbbell,band` into a bitmask; None when the list is malformed."""
    parts = token.split(",")
    if len(parts) == 0 or len(parts) > 4:
        return None
    mask = 0
    none_seen = False
    for part in parts:
        idx = parse_choice(part, EQUIPS)
        if idx is None:
            return None
        if part == "none":
            none_seen = True
        bit = 1 << idx
        if mask & bit:
            return None
        mask |= bit
    if none_seen and len(parts) > 1:
        return None
    if none_seen:
        return mask
    return mask | 1
