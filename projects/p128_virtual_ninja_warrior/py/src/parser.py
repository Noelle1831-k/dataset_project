"""Line tokenizer and integer validation helpers for the ninja engine."""


def tokenize(line):
    parts = []
    for chunk in line.strip().split(" "):
        if chunk != "":
            parts.append(chunk)
    return parts


def parse_int(text):
    if text is None or text == "":
        return None
    sign = 1
    body = text
    if text[0] == "+":
        body = text[1:]
    elif text[0] == "-":
        sign = -1
        body = text[1:]
    if body == "" or not body.isdigit():
        return None
    return sign * int(body)


def parse_args(tokens, count):
    if len(tokens) != count + 1:
        return None
    values = []
    for index in range(1, count + 1):
        value = parse_int(tokens[index])
        if value is None:
            return None
        values.append(value)
    return values


def in_range(value, low, high):
    return value is not None and low <= value <= high


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
