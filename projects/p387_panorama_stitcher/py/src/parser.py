"""Line tokenizer and strict integer/id argument parsers."""

MAX_ID_LEN = 16
INT_LIMIT = 1000000
INT_DIGITS = 12


def split_tokens(line):
    return line.split()


def count_args(tokens, expected):
    return len(tokens) == expected


def parse_int(token):
    if token is None or len(token) == 0:
        return None
    if len(token) > INT_DIGITS:
        return None
    start = 0
    if token[0] == "+" or token[0] == "-":
        start = 1
    if start >= len(token):
        return None
    index = start
    while index < len(token):
        char = token[index]
        if char < "0" or char > "9":
            return None
        index += 1
    value = int(token)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if token is None:
        return False
    if len(token) < 1 or len(token) > MAX_ID_LEN:
        return False
    for char in token:
        if "a" <= char <= "z":
            continue
        if "A" <= char <= "Z":
            continue
        if "0" <= char <= "9":
            continue
        if char == "_" or char == "-":
            continue
        return False
    return True
