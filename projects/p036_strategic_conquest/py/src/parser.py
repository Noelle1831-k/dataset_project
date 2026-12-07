"""Line tokenizer and primitive argument validation for Strategic Conquest."""

TERRAIN_NAMES = ("PLAIN", "FOREST", "HILL", "MOUNTAIN", "WATER")
TERRAIN_DEFENSE = (0, 1, 2, 4, 0)
NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(text):
    body = text
    sign = 1
    if body.startswith("+"):
        body = body[1:]
    elif body.startswith("-"):
        body = body[1:]
        sign = -1
    if not body or len(body) > 9:
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def valid_empire_name(text):
    if not text or len(text) > 15:
        return False
    for ch in text:
        if ch not in NAME_CHARS:
            return False
    return True


def terrain_name(code):
    if code < 0 or code >= len(TERRAIN_NAMES):
        return "PLAIN"
    return TERRAIN_NAMES[code]


def defense_bonus(code):
    if code < 0 or code >= len(TERRAIN_DEFENSE):
        return 0
    return TERRAIN_DEFENSE[code]


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
