"""Strict line tokenizing and integer conversion helpers."""
MAX_ID = 999999
MAX_TITLE = 64
MAX_CATEGORY = 32
MAX_DESC = 80


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, low, high):
    if token is None or len(token) == 0:
        return None
    if token[0] == "+" or token[0] == "-":
        sign = -1 if token[0] == "-" else 1
        digits = token[1:]
    else:
        sign = 1
        digits = token
    if not digits:
        return None
    for ch in digits:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(digits)
    if value < low or value > high:
        return None
    return value


def valid_text(token, limit):
    if token is None:
        return False
    if len(token) == 0 or len(token) > limit:
        return False
    for ch in token:
        if ord(ch) < 33 or ord(ch) > 126:
            return False
    return True


def command_of(tokens):
    if len(tokens) == 0:
        return ""
    return tokens[0]


def count_is(tokens, expected):
    return len(tokens) == expected


def error_line(code):
    return "ERR " + code


def read_lines(stream):
    while True:
        line = stream.readline()
        if not line:
            return
        yield line


def upper_mode(token):
    if token is None:
        return ""
    return token.upper()
