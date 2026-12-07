"""Command tokenizer and strict integer parsing helpers."""

COMMANDS = ("INIT", "BUILD", "TRAIN", "TICK", "RAID", "UNDO", "QUERY", "RANK", "STATS", "QUIT")


def tokenize(line):
    return line.split()


def is_unsigned(token):
    if not token:
        return False
    for ch in token:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token, low, high):
    body = token
    sign = 1
    if body[:1] == "-":
        sign = -1
        body = body[1:]
    elif body[:1] == "+":
        body = body[1:]
    if not is_unsigned(body):
        return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_command(token):
    name = token.upper()
    if name not in COMMANDS:
        return None
    return name


def lower_token(token):
    return token.lower()
