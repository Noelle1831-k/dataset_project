"""Line and integer parsing helpers for the planner protocol."""

INT_LIMIT = 10


def tokenize(line):
    if line is None:
        return []
    return line.strip().split()


def is_int_token(token):
    if token is None:
        return False
    if len(token) == 0:
        return False
    if token[0] == "-" or token[0] == "+":
        return len(token) > 1 and token[1:].isdigit()
    return token.isdigit()


def parse_int(token):
    if not is_int_token(token):
        return None
    digits = token[1:] if token[0] in "+-" else token
    if len(digits) > INT_LIMIT:
        return None
    value = int(digits)
    if token[0] == "-":
        return -value
    return value


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def valid_arity(tokens, expected):
    if tokens is None:
        return False
    return len(tokens) == expected
