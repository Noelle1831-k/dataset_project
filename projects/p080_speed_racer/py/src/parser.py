"""Tokenizing and strictly validated integer parsing helpers."""

MODES = ("S", "T", "M")
TRACKS = ("PLAIN", "ALPINE", "COASTAL", "URBAN")
WEATHERS = ("CLEAR", "WET", "STORM")
MAX_ID_LEN = 31
INT_LIMIT = 9007199254740991


def tokenize(line):
    return line.split()


def parse_int(text):
    """Return the integer value of a plain decimal token, or None."""
    body = text
    sign = 1
    if body and (body[0] == "+" or body[0] == "-"):
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value > INT_LIMIT or value < -INT_LIMIT:
        return None
    return value


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def index_of(table, text):
    upper = text.upper()
    for i in range(len(table)):
        if table[i] == upper:
            return i
    return -1


def mode_index(text):
    return index_of(MODES, text)


def track_index(text):
    return index_of(TRACKS, text)


def weather_index(text):
    return index_of(WEATHERS, text)


def valid_id(text):
    if len(text) == 0 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if ch == " " or ch == "\t":
            return False
    return True
