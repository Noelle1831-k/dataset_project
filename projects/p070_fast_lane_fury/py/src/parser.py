"""Line tokenizer and scalar parsers for the Fast Lane Fury CLI."""

ID_LIMIT = 16
NAME_LIMIT = 20
TRACK_LIMIT = 12


def tokenize(line):
    return line.strip().split()


def is_ascii_alnum(ch):
    if "0" <= ch <= "9":
        return True
    if "A" <= ch <= "Z":
        return True
    return "a" <= ch <= "z"


def parse_int(text):
    if text is None or text == "":
        return None
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def parse_range(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_token(text, limit):
    if text is None:
        return False
    if len(text) < 1 or len(text) > limit:
        return False
    for ch in text:
        if is_ascii_alnum(ch) or ch == "_":
            continue
        return False
    return True


def parse_track(text):
    if not valid_token(text, TRACK_LIMIT):
        return None
    return text.upper()
