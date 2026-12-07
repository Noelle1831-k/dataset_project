"""Line tokenization and strict non-negative integer parsing."""


def tokenize(line):
    text = line.strip()
    if not text:
        return None
    return text.split()


def command_of(tokens):
    if tokens is None or len(tokens) == 0:
        return None
    return tokens[0].upper()


def parse_uint(token):
    if token is None or token == "":
        return None
    if token[0] == "+":
        token = token[1:]
    if token == "":
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < 0:
        return None
    return value


def parse_uint_args(tokens, count, offset=1):
    if tokens is None or len(tokens) != count + offset:
        return None
    values = []
    for index in range(offset, offset + count):
        value = parse_uint(tokens[index])
        if value is None:
            return None
        values.append(value)
    return values


def parse_positive(token):
    value = parse_uint(token)
    if value is None or value <= 0:
        return None
    return value


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high
