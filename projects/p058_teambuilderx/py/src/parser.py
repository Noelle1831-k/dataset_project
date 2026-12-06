"""Token, integer and identifier validation helpers."""

MAX_ID_LEN = 31
MAX_NAME_LEN = 47
MAX_SPORT_LEN = 23
INT64_MIN = -(1 << 63)
INT64_MAX = (1 << 63) - 1


def tokenize(line):
    clean = line.strip()
    if not clean:
        return []
    return clean.split()


def parse_int(token):
    if token is None or token == "":
        return None
    start = 0
    if token[0] in "+-":
        start = 1
        if len(token) == 1:
            return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < INT64_MIN or value > INT64_MAX:
        return None
    return value


def valid_token(value, limit):
    if value is None:
        return False
    size = len(value)
    return size >= 1 and size <= limit


def valid_id(value):
    return valid_token(value, MAX_ID_LEN)


def valid_name(value):
    return valid_token(value, MAX_NAME_LEN)


def valid_sport(value):
    return valid_token(value, MAX_SPORT_LEN)


def valid_position(value):
    return value == "GK" or value == "DEF" or value == "MID" or value == "FWD"


def position_bonus(value):
    if value == "GK":
        return 3
    if value == "DEF":
        return 5
    if value == "MID":
        return 4
    if value == "FWD":
        return 6
    return 0
