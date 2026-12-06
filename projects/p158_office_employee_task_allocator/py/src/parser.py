"""Token, integer and word validation helpers for the allocator protocol."""

MAX_INT = 1000000000
MAX_SKILLS = 8


def tokenize(line):
    """Split a raw protocol line on any run of whitespace."""
    stripped = line.strip()
    if len(stripped) == 0:
        return []
    return stripped.split()


def parse_int(tok):
    """Strict signed decimal parser; returns None on any syntax violation."""
    if tok is None or len(tok) == 0 or len(tok) > 10:
        return None
    start = 0
    if tok[0] == "-":
        start = 1
        if len(tok) == 1:
            return None
    for i in range(start, len(tok)):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
    value = int(tok)
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value


def is_word(tok, limit):
    """A protocol word uses only letters, digits, underscore and dash."""
    if tok is None or len(tok) == 0 or len(tok) > limit:
        return False
    for ch in tok:
        if ch.isalnum() or ch == "_":
            continue
        if ch == "-":
            continue
        return False
    return True


def parse_skills(tok):
    """Parse a comma separated skill list, de-duplicating left to right."""
    if tok is None or len(tok) == 0 or len(tok) > 140:
        return None
    parts = tok.split(",")
    if len(parts) < 1 or len(parts) > MAX_SKILLS:
        return None
    skills = []
    for item in parts:
        if not is_word(item, 16):
            return None
        if item not in skills:
            skills.append(item)
    return skills


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high
