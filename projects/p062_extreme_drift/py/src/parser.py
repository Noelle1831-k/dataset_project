def split_line(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int(token):
    if token is None:
        return None
    if len(token) == 0:
        return None
    start = 0
    if token[0] == "+" or token[0] == "-":
        start = 1
    if start == len(token):
        return None
    value = 0
    index = start
    while index < len(token):
        code = ord(token[index])
        if code < 48 or code > 57:
            return None
        value = value * 10 + (code - 48)
        if value > 100000000:
            return None
        index += 1
    if token[0] == "-":
        return -value
    return value


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if token is None or len(token) == 0 or len(token) > 16:
        return False
    index = 0
    while index < len(token):
        code = ord(token[index])
        letter = 65 <= code <= 90 or 97 <= code <= 122
        digit = 48 <= code <= 57
        if not letter and not digit and code != 95:
            return False
        index += 1
    return True
