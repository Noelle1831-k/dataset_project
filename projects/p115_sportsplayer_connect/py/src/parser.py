"""Line tokenizer plus strict scalar validation helpers for the CLI engine."""

ID_MAX_LEN = 12
SPORT_MAX_LEN = 8
CLOCK_MAX = 1440
SKILL_LOW = 1
SKILL_HIGH = 10


def split_tokens(line):
    return line.split()


def is_blank(line):
    return len(line.strip()) == 0


def is_comment(line):
    stripped = line.strip()
    return stripped.startswith("#")


def _ascii_letter(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    return False


def _ascii_digit(ch):
    return "0" <= ch <= "9"


def parse_int(text):
    """Strict signed base-10 parse; returns None when the token is malformed."""
    if text is None or len(text) == 0:
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0:
        return None
    value = 0
    for ch in body:
        if not _ascii_digit(ch):
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 100000000:
            return None
    return sign * value


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def valid_id(text):
    if text is None:
        return False
    if len(text) < 1 or len(text) > ID_MAX_LEN:
        return False
    for ch in text:
        if ch == "_":
            continue
        if _ascii_letter(ch) or _ascii_digit(ch):
            continue
        return False
    return True


def valid_sport(text):
    if text is None:
        return False
    if len(text) < 1 or len(text) > SPORT_MAX_LEN:
        return False
    for ch in text:
        if not _ascii_letter(ch):
            return False
    return True


def normalize_sport(text):
    if text is None:
        return ""
    return text.upper()
