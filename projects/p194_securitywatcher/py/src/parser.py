"""Line tokenizer and strict scalar validators for SecurityWatcher."""

ID_MAX = 16
NAME_MAX = 32


def tokenize(line):
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def valid_id(token):
    if token is None:
        return False
    if len(token) < 1 or len(token) > ID_MAX:
        return False
    for ch in token:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def valid_kind(token):
    return token in ("process", "file", "log")


def valid_name(token):
    if token is None:
        return False
    return 1 <= len(token) <= NAME_MAX


def parse_int(token):
    if token is None or token == "":
        return None
    body = token[1:] if token[0] == "-" else token
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(token)


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value
