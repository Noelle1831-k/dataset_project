"""Line tokenizer and validation helpers for the coverage heatmap engine."""

NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./:-"
INT_CHARS = "0123456789"
MAX_INT = 1000000000


def split_tokens(line):
    tokens = []
    current = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current:
                tokens.append("".join(current))
                current = []
        else:
            current.append(ch)
    if current:
        tokens.append("".join(current))
    return tokens


def is_int_token(token):
    if len(token) == 0 or len(token) > 10:
        return False
    for ch in token:
        if ch not in INT_CHARS:
            return False
    return True


def to_int(token):
    value = 0
    for ch in token:
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_INT:
            return -1
    return value


def valid_name(token):
    if len(token) == 0 or len(token) > 64:
        return False
    for ch in token:
        if ch not in NAME_CHARS:
            return False
    return True


def parse_command(line):
    tokens = split_tokens(line)
    if len(tokens) == 0:
        return "", []
    command = tokens[0].upper()
    return command, tokens[1:]


def expect_args(args, low, high):
    return low <= len(args) <= high
