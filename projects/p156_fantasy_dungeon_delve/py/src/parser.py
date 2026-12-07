MAX_TOKEN_INT = 10 ** 15


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(text):
    if text is None or text == "":
        raise ValueError("empty integer")
    sign = 1
    body = text
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "" or not body.isdigit():
        raise ValueError("malformed integer")
    value = sign * int(body)
    if value < -MAX_TOKEN_INT or value > MAX_TOKEN_INT:
        raise ValueError("integer out of range")
    return value


def is_identifier(text):
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def in_range(value, low, high):
    return low <= value <= high


def valid_status(text):
    return text in ("unexplored", "cleared", "failed")
