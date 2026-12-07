"""Line tokenizer plus strict integer and domain validation helpers."""

MAX_SIDE = 64
MAX_PATTERN_SIDE = 8
MAX_CELLS = 4096
INT_LIMIT = 1000000000
ROTATIONS = (0, 90, 180, 270)


def tokenize(line):
    return line.strip().split()


def parse_int(token):
    if token is None:
        return (False, 0)
    body = token
    sign = 1
    if body.startswith("-"):
        sign = -1
        body = body[1:]
    if body == "":
        return (False, 0)
    for ch in body:
        if ch < "0" or ch > "9":
            return (False, 0)
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    value = value * sign
    if value > INT_LIMIT or value < -INT_LIMIT:
        return (False, 0)
    return (True, value)


def parse_uint(token):
    ok, value = parse_int(token)
    if not ok or value < 0:
        return (False, 0)
    return (True, value)


def in_range(value, low, high):
    return low <= value <= high


def valid_color(value):
    return in_range(value, 0, 9)


def valid_rotation(value):
    for rot in ROTATIONS:
        if rot == value:
            return True
    return False


def valid_dims(width, height):
    if not in_range(width, 1, MAX_SIDE):
        return False
    if not in_range(height, 1, MAX_SIDE):
        return False
    return width * height <= MAX_CELLS


def valid_pattern_dims(width, height):
    if not in_range(width, 1, MAX_PATTERN_SIDE):
        return False
    return in_range(height, 1, MAX_PATTERN_SIDE)


def parse_cells(text, count):
    if text is None or len(text) != count:
        return None
    cells = []
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        cells.append(ord(ch) - 48)
    return cells


def require_arity(tokens, expected):
    return len(tokens) == expected
