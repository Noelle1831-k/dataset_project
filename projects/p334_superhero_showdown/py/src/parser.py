MAX_TOKEN = 16


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def valid_token(text):
    if not text or len(text) > MAX_TOKEN:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def parse_int(text):
    if not text:
        return None
    body = text
    if body[0] in "+-":
        body = body[1:]
    if not body or not body.isdigit():
        return None
    try:
        return int(text, 10)
    except ValueError:
        return None


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None:
        return None, "ARG"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def require_count(tokens, wanted):
    if len(tokens) - 1 != wanted:
        return False
    return True


def format_error(code):
    return "ERR " + code


def split_id(tokens, index):
    if index >= len(tokens):
        return None
    token = tokens[index]
    if not valid_token(token):
        return None
    return token
