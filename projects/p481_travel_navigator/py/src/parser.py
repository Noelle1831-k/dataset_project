"""Line tokenizer plus primitive integer and word validators."""

CATEGORIES = ("city", "landmark", "food", "park", "transit", "hotel")
MODES = ("walk", "bus", "train", "ferry")
MAX_ID = 1000000
MAX_MINUTES = 100000
MAX_PHONE = 999999999


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, lo, hi):
    """Strict base-10 parse; returns None when malformed or out of range."""
    if token is None or len(token) == 0 or len(token) > 12:
        return None
    body = token
    sign = 1
    if body[0] == "-" or body[0] == "+":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < lo or value > hi:
        return None
    return value


def parse_id(token):
    return parse_int(token, 1, MAX_ID)


def parse_word(token):
    """Name token must be a single non-empty word of at most 16 characters."""
    if token is None or len(token) == 0 or len(token) > 16:
        return None
    for ch in token:
        if ch == " " or ch == "\t":
            return None
    return token


def parse_category(token):
    if token in CATEGORIES:
        return token
    return None


def parse_mode(token):
    if token in MODES:
        return token
    return None


def parse_flag(token):
    if token == "1":
        return 1
    if token == "0":
        return 0
    return None


def parse_phone(token):
    return parse_int(token, 0, MAX_PHONE)
