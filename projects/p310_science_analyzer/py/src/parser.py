MAX_ID_LEN = 31
MAX_METRIC_LEN = 31
MIN_VALUE = -1000000
MAX_VALUE = 1000000


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(text, low=MIN_VALUE, high=MAX_VALUE):
    if not text:
        return None
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body or not body.isdigit():
        return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def is_identifier(text):
    if not text or len(text) > MAX_ID_LEN:
        return False
    for i, ch in enumerate(text):
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return False
    return text[0].isalpha()


def is_metric(text):
    if not text or len(text) > MAX_METRIC_LEN:
        return False
    if not text[0].isalpha():
        return False
    for ch in text[1:]:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def normalize_metric(text):
    return text.lower()


def command_name(text):
    return text.upper()


def arity_ok(tokens, expected):
    return len(tokens) == expected
