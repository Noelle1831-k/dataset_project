MODES = ("WALK", "BUS", "METRO", "CAR", "BIKE")
MODE_RANK = {"METRO": 0, "BUS": 1, "BIKE": 2, "CAR": 3, "WALK": 4}
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    parts = line.strip().split()
    return parts


def parse_int(text, low, high):
    if text is None or len(text) == 0:
        return False, 0
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0:
        return False, 0
    for ch in body:
        if ch < "0" or ch > "9":
            return False, 0
    try:
        value = int(text)
    except ValueError:
        return False, 0
    if value < low or value > high:
        return False, 0
    return True, value


def valid_name(text):
    if text is None:
        return False
    if len(text) < 1 or len(text) > 31:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def valid_mode(text):
    return text in MODES


def mode_rank(mode):
    if mode in MODE_RANK:
        return MODE_RANK[mode]
    return 99
