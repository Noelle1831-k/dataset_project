import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,20}$")
SOUND_RE = re.compile(r"^[a-z0-9_]{1,16}$")
INT_RE = re.compile(r"^[+-]?[0-9]+$")
FIELDS = ("sound", "step", "vel")


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if not INT_RE.match(token):
        return None
    return int(token)


def is_id(token):
    return bool(ID_RE.match(token))


def is_sound(token):
    return bool(SOUND_RE.match(token))


def is_field(token):
    return token in FIELDS


def bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None, "ARGS"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def checked_line(line):
    tokens = tokenize(line)
    if not tokens:
        return None
    return tokens
