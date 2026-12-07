ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
DIGITS = "0123456789"


def tokenize(line):
    return line.split()


def parse_int(text, low, high):
    if not text:
        return None
    sign = 1
    body = text
    if text[0] in "+-":
        sign = -1 if text[0] == "-" else 1
        body = text[1:]
    if not body:
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def split_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None, []
    return tokens[0], tokens[1:]
