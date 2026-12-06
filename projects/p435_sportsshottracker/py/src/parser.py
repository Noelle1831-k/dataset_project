SHOT_TYPES = {"2PT": 0, "3PT": 1, "FT": 2}
STATUSES = {"all": 0, "made": 1, "missed": 2}


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_uint(token, low, high):
    if token is None or not token:
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in token:
        value = value * 10 + (ord(ch) - 48)
        if value > high:
            return None
    if value < low or value > high:
        return None
    return value


def valid_name(token):
    if token is None or not token or len(token) > 32:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-.")):
            return False
    return True


def parse_type(token):
    if token not in SHOT_TYPES:
        return None
    return SHOT_TYPES[token]


def parse_status(token):
    if token not in STATUSES:
        return None
    return STATUSES[token]


def parse_metric(token):
    values = {"accuracy": 0, "points": 1, "volume": 2}
    if token not in values:
        return None
    return values[token]


def parse_shot_args(tokens):
    if len(tokens) != 5:
        return None
    ident, player, type_text, distance_text, made_text = tokens
    if not valid_name(ident) or not valid_name(player):
        return None
    type_code = parse_type(type_text)
    distance = parse_uint(distance_text, 0, 99)
    made = parse_uint(made_text, 0, 1)
    if type_code is None or distance is None or made is None:
        return None
    return {
        "id": ident,
        "player": player,
        "type": type_code,
        "distance": distance,
        "made": made,
    }
