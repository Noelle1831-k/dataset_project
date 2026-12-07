"""Token and integer parsing helpers for the trip planner."""

MAX_CITY_LEN = 12
ID_LO = 1
ID_HI = 999999
FIELDS = ("distance", "minutes", "cost", "traffic")
LIMITS = {
    "distance": (1, 10000),
    "minutes": (1, 100000),
    "cost": (0, 10000000),
    "traffic": (0, 100),
}


def split_line(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    if text is None:
        return None
    body = text
    if body.startswith("+"):
        body = body[1:]
    if not body:
        return None
    start = 1 if body[0] == "-" else 0
    if start == len(body):
        return None
    for i in range(start, len(body)):
        if body[i] < "0" or body[i] > "9":
            return None
    try:
        return int(body)
    except ValueError:
        return None


def parse_range(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_city(token):
    if token is None or len(token) == 0 or len(token) > MAX_CITY_LEN:
        return False
    for ch in token:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")):
            return False
    return True


def parse_modes(mode):
    return mode in ("short", "cheap", "calm")


def route_args(tokens):
    if len(tokens) != 8:
        return None
    rid = parse_range(tokens[1], ID_LO, ID_HI)
    if rid is None:
        return None
    origin = tokens[2]
    dest = tokens[3]
    if not valid_city(origin) or not valid_city(dest):
        return None
    values = []
    for index, field in enumerate(FIELDS):
        low, high = LIMITS[field]
        value = parse_range(tokens[4 + index], low, high)
        if value is None:
            return None
        values.append(value)
    return (rid, origin, dest, values[0], values[1], values[2], values[3])
