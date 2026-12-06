"""Line tokenizer plus primitive argument parsers and validators."""

MUSCLES = ("chest", "back", "legs", "shoulders", "arms", "core")
LEVELS = {"beginner": 1, "intermediate": 2, "advanced": 3}
LEVEL_CAP = {1: 2, 2: 3, 3: 5}
EQUIPS = {"none": 0, "dumbbell": 1, "barbell": 2, "machine": 3}
GOALS = ("loss", "gain", "endurance")
ID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_-"


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse an optionally signed decimal integer, None when malformed."""
    if tok is None or tok == "":
        return None
    start = 0
    if tok[0] == "+" or tok[0] == "-":
        start = 1
    if start >= len(tok):
        return None
    body = tok[start:]
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def in_range(value, low, high):
    """Inclusive integer range test that rejects unparsable values."""
    if value is None:
        return False
    return value >= low and value <= high


def valid_id(text):
    """Ids are short lowercase ascii tokens so cross-language output matches."""
    if not text or len(text) > 16:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def parse_muscle(text):
    """Return the canonical muscle name or None if unknown."""
    if text is None:
        return None
    for name in MUSCLES:
        if text == name:
            return name
    return None


def parse_level(text):
    """Return the numeric level rank for a level keyword."""
    if text is None:
        return None
    return LEVELS.get(text)


def parse_equip(text):
    """Return the numeric equipment code for an equipment keyword."""
    if text is None:
        return None
    return EQUIPS.get(text)


def parse_goal(text):
    """Return the canonical goal keyword or None."""
    if text is None:
        return None
    for goal in GOALS:
        if text == goal:
            return goal
    return None


def arity(tokens, expected):
    """True when the token list length matches the expected arity."""
    return len(tokens) == expected
