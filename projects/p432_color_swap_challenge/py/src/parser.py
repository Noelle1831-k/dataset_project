"""Token and integer parsing helpers for the line protocol."""


def tokenize(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int_token(token):
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "" or not body.isdigit():
        return None
    return sign * int(body)


def parse_command(parts):
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]


def exactly(args, count):
    return len(args) == count


def between(value, low, high):
    return value is not None and low <= value <= high


def parse_many(args):
    values = []
    for token in args:
        value = parse_int_token(token)
        if value is None:
            return None
        values.append(value)
    return values
