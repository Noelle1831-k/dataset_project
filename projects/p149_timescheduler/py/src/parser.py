"""Token and primitive validation helpers for the line protocol."""


def tokenize(line):
    return line.strip().split()


def parse_int(text):
    if text is None or len(text) == 0:
        return None
    body = text
    if body[0] == "+" or body[0] == "-":
        body = body[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(text)
    except ValueError:
        return None


def parse_uint(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        code = ord(ch)
        letter = (code >= 65 and code <= 90) or (code >= 97 and code <= 122)
        digit = code >= 48 and code <= 57
        if not (letter or digit or ch == "_"):
            return False
    return True


def valid_title(text):
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def require_count(tokens, wanted):
    return len(tokens) == wanted


def valid_task_args(parts):
    if not valid_id(parts[0]):
        return False
    if not valid_title(parts[1]):
        return False
    priority = parse_uint(parts[2], 1, 5)
    duration = parse_uint(parts[3], 1, 1440)
    deadline = parse_uint(parts[4], 0, 100000)
    return priority is not None and duration is not None and deadline is not None


def parse_window(tokens):
    if len(tokens) != 3:
        return None
    start = parse_uint(tokens[1], 0, 1440)
    end = parse_uint(tokens[2], 0, 1440)
    if start is None or end is None or start >= end:
        return None
    return (start, end)
