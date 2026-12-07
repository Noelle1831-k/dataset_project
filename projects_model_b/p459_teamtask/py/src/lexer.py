"""Token and numeric decoding helpers for the TeamTask line protocol."""


def tokenize(line):
    return line.strip().split()


def is_integer(token):
    body = token[1:] if token.startswith("-") else token
    return bool(body) and body.isdigit()


def parse_integer(token):
    return int(token) if is_integer(token) else None


def bounded_integer(token, low, high):
    value = parse_integer(token)
    if value is None:
        return None, "SYNTAX"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def valid_identifier(token):
    if not token or len(token) > 32:
        return False
    for char in token:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def split_assignment(token):
    if "=" not in token:
        return None, None
    key, value = token.split("=", 1)
    if not key or not value:
        return None, None
    return key, value
