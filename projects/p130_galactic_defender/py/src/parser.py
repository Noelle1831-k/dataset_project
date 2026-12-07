"""Line protocol tokenizer and strict integer validation."""


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if token is None:
        return None
    if len(token) == 0 or token in ("+", "-"):
        return None
    sign = 1
    index = 0
    first = token[0]
    if first == "-" or first == "+":
        sign = -1 if first == "-" else 1
        index = 1
        if index == len(token):
            return None
    value = 0
    while index < len(token):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            return None
        index += 1
    return sign * value


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def normalize_command(token):
    if token is None:
        return None
    return token.upper()


def has_arity(args, expected):
    return len(args) == expected


def command_name(tokens):
    if len(tokens) == 0:
        return None
    return normalize_command(tokens[0])


def command_args(tokens):
    if len(tokens) <= 1:
        return []
    return tokens[1:]


def joined_args(args):
    if not args:
        return ""
    return " ".join(args)
