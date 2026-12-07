"""Tokenizer, identifier validation and shared cost tables."""

RESOURCE_CAP = 999999
MAX_BUILDING = 20
MAX_TECH = 5
MAX_TURNS = 50

BUILDING_COSTS = {
    "farm": (10, 5, 0),
    "mine": (15, 10, 0),
    "lumberyard": (12, 8, 0),
    "barracks": (20, 15, 5),
    "wall": (25, 5, 10),
}

UNIT_COSTS = {
    "infantry": (5, 3, 0),
    "archer": (8, 4, 2),
    "cavalry": (12, 6, 4),
}

TECH_NAMES = ("agriculture", "metallurgy", "logistics")
UNIT_NAMES = ("infantry", "archer", "cavalry")
BUILDING_NAMES = ("farm", "mine", "lumberyard", "barracks", "wall")


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def keyword(text):
    return text.lower()


def valid_id(text):
    """Identifiers start with an ASCII letter and stay within 16 characters."""
    if len(text) < 1 or len(text) > 16:
        return False
    first = text[0]
    if first < "A" or first > "Z":
        if first < "a" or first > "z":
            return False
    for ch in text[1:]:
        if ch == "_":
            continue
        if ch < "0" or ch > "9":
            if ch < "A" or ch > "Z":
                if ch < "a" or ch > "z":
                    return False
    return True


def parse_int(text):
    """Parse an optionally signed decimal integer; reject everything else."""
    if not text:
        return (False, 0)
    body = text
    negate = False
    if body[0] == "+" or body[0] == "-":
        negate = body[0] == "-"
        body = body[1:]
    if not body:
        return (False, 0)
    if len(body) > 9:
        return (False, 0)
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
    if negate:
        value = -value
    return (True, value)


def err(code):
    return "ERR " + code


def bump(value, gain):
    """Add to a resource store without exceeding the protocol ceiling."""
    total = value + gain
    if total > RESOURCE_CAP:
        return RESOURCE_CAP
    return total


def int_in_range(text, low, high):
    """Return (status, value) where status is OK, BAD_ARG or ARG_RANGE."""
    ok, value = parse_int(text)
    if not ok:
        return ("BAD_ARG", 0)
    if value < low or value > high:
        return ("ARG_RANGE", 0)
    return ("OK", value)
