"""Line tokenisation and scalar validation for the match engine."""

SPORTS = {"SOCCER": 1, "BASKET": 2, "HOCKEY": 1}
VENUES = ("HOME", "AWAY", "NEUTRAL")
WEATHERS = ("CLEAR", "RAIN", "WIND")
ACTIONS = ("ATTACK", "DEFEND", "PRESS", "REST")
MAX_ROSTER = 5
MAX_NAME_LEN = 12


def split_line(line):
    tokens = []
    for part in line.strip().split():
        tokens.append(part)
    return tokens


def is_digit(ch):
    return "0" <= ch <= "9"


def parse_int(token, low, high):
    if token is None or len(token) == 0:
        return None
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        return None
    for index in range(start, len(token)):
        if not is_digit(token[index]):
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def is_alpha_num(ch):
    if "a" <= ch <= "z" or "A" <= ch <= "Z":
        return True
    return is_digit(ch)


def valid_name(token):
    if token is None or len(token) < 1 or len(token) > MAX_NAME_LEN:
        return False
    for ch in token:
        if not is_alpha_num(ch) and ch != "_":
            return False
    return True


def upper(token):
    return token.upper() if token is not None else ""


def contains(table, key):
    for item in table:
        if item == key:
            return True
    return False


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
