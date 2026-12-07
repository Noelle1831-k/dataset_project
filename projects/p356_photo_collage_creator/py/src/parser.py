"""Tokenisation and bounded integer parsing for the collage engine."""

INT_LIMIT = 1000000000


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if token is None or token == "":
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for index in range(start, len(token)):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
    if len(token) - start > 18:
        return None
    value = int(token)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def parse_unsigned(token):
    value = parse_int(token)
    if value is None or value < 0:
        return None
    return value


def parse_id(token):
    value = parse_unsigned(token)
    if value is None:
        return None
    if value < 1 or value > 999999:
        return None
    return value


def parse_color(token):
    value = parse_unsigned(token)
    if value is None or value > 16777215:
        return None
    return value


def parse_canvas_size(token):
    value = parse_unsigned(token)
    if value is None or value < 1 or value > 100000:
        return None
    return value


def parse_coordinate(token):
    value = parse_unsigned(token)
    if value is None or value > 100000:
        return None
    return value


def parse_dimension(token):
    value = parse_unsigned(token)
    if value is None or value < 1 or value > 20000:
        return None
    return value


def parse_rotation(token):
    value = parse_unsigned(token)
    if value is None or value > 359:
        return None
    if value % 90 != 0:
        return None
    return value


def parse_border(token):
    value = parse_unsigned(token)
    if value is None or value > 64:
        return None
    return value


def parse_area_floor(token):
    value = parse_unsigned(token)
    if value is None or value > 1000000000:
        return None
    return value


def parse_count(token):
    value = parse_unsigned(token)
    if value is None or value > 256:
        return None
    return value


def expect_arity(tokens, count):
    return len(tokens) == count
