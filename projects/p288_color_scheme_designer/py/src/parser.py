"""Line tokenizer and strict scalar validators for the palette engine."""

ID_MAX = 16
NAME_MAX = 12
ALLOWED = set("abcdefghijklmnopqrstuvwxyz0123456789_-")


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    if token is None or token == "":
        return None
    body = token
    if body[0] in "+-":
        if len(body) == 1:
            return None
        body = body[1:]
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(token)
    except ValueError:
        return None


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high


def parse_token_id(token):
    if token is None:
        return None
    if len(token) < 1 or len(token) > ID_MAX:
        return None
    for ch in token:
        if ch not in ALLOWED:
            return None
    return token


def parse_name(token):
    if token is None:
        return None
    if len(token) < 1 or len(token) > NAME_MAX:
        return None
    for ch in token:
        if ch not in ALLOWED:
            return None
    return token


FIELDS = ("hue", "sat", "bri", "name")


def parse_field(token):
    if token in FIELDS:
        return token
    return None
