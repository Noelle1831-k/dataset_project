"""Line tokenizing and primitive argument parsing helpers."""

MAX_CELL = 9
MAX_BOARD = 100
MAX_STEPS = 3
MAX_RESOURCE = 1000000
INT_LIMIT = 2147483647


def tokenize(line):
    return line.strip().split()


def is_digit(ch):
    return "0" <= ch <= "9"


def is_letter(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_identifier(token):
    if not token or len(token) > 16:
        return False
    for ch in token:
        if not (is_letter(ch) or is_digit(ch) or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(token):
    """Strict signed integer parse; returns (ok, value)."""
    if not token:
        return (False, 0)
    index = 0
    sign = 1
    if token[0] == "-":
        sign = -1
        index = 1
    elif token[0] == "+":
        index = 1
    if index >= len(token):
        return (False, 0)
    value = 0
    while index < len(token):
        ch = token[index]
        if not is_digit(ch):
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return (False, 0)
        index += 1
    return (True, sign * value)


def parse_positive(token, low, high):
    """Parse a bounded integer argument; returns (ok, value)."""
    ok, value = parse_int(token)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def expect_arity(tokens, count):
    if len(tokens) != count:
        return False
    return True


def command_of(tokens):
    if not tokens:
        return ""
    return tokens[0].upper()
