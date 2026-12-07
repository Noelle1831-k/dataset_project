"""Line tokenizing and integer/field validation for the Music Blendr engine."""

FIELDS = ("bpm", "pitch", "gain", "dur")
BPM_MIN = 40
BPM_MAX = 300
PITCH_MIN = -24
PITCH_MAX = 24
GAIN_MAX = 10000
DUR_MIN = 100
DUR_MAX = 3600000


def split_tokens(line):
    """Split a raw input line into tokens, or an empty list when blank."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    """Strict decimal integer parser; returns None for malformed tokens."""
    if text is None:
        return None
    body = text
    sign = 1
    if body.startswith("-") or body.startswith("+"):
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body:
        return None
    index = 0
    while index < len(body):
        ch = body[index]
        if ch < "0" or ch > "9":
            return None
        index += 1
    value = sign * int(body)
    if value < -2147483648 or value > 2147483647:
        return None
    return value


def valid_id(token):
    """Ids are 1..16 chars of lowercase letters, digits and underscores."""
    if token is None or len(token) == 0 or len(token) > 16:
        return False
    for ch in token:
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def field_bounds(field):
    if field == "bpm":
        return (BPM_MIN, BPM_MAX)
    if field == "pitch":
        return (PITCH_MIN, PITCH_MAX)
    if field == "gain":
        return (0, GAIN_MAX)
    if field == "dur":
        return (DUR_MIN, DUR_MAX)
    return None


def valid_field(field):
    return field in FIELDS


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high
