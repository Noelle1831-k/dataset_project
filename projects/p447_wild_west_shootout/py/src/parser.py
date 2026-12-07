"""Strict token and value parsing for the shootout engine."""

ROLES = ("COWBOY", "OUTLAW", "CIVILIAN")
MODES = ("DUEL", "RAID")

WEAPONS = {
    "REVOLVER": (1, 16, 30, 1, 12, 6),
    "SHOTGUN": (2, 26, 20, 1, 8, 3),
    "RIFLE": (1, 20, 42, 4, 20, 10),
}


def to_int(text):
    """Parse an ASCII signed decimal integer without Python-only syntax."""
    if not text:
        return None
    start = 0
    if text[0] in "+-":
        start = 1
    if start == len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def bounded(text, low, high):
    value = to_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def parse_role(text):
    return text if text in ROLES else None


def parse_mode(text):
    return text if text in MODES else None


def parse_weapon(text):
    return text if text in WEAPONS else None


def weapon_stats(name):
    return WEAPONS.get(name)


def tokens(line):
    return line.split()
