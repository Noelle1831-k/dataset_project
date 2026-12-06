"""Line tokenizer and strict integer argument helpers."""

MAX_ABS = 10 ** 15


def tokenize(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def is_blank(line):
    return line.strip() == ""


def _ascii_digits(body):
    if body == "":
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token, lo, hi):
    """Return the bounded integer, or None when the token is not valid."""
    if token is None or token == "":
        return None
    body = token
    if body[0] == "+" or body[0] == "-":
        body = body[1:]
    if not _ascii_digits(body):
        return None
    if len(body) > 18:
        return None
    value = int(token)
    if value < lo or value > hi:
        return None
    return value


def parse_ident(token):
    """Identifiers are non-empty tokens without control characters."""
    if token is None or token == "":
        return None
    if len(token) > 64:
        return None
    for ch in token:
        if ch.isspace() or ch < "!" or ch == "|":
            return None
    return token


def want_args(tokens, count):
    return len(tokens) == count


def bounded_pair(lo_token, hi_token, lo, hi):
    first = parse_int(lo_token, lo, hi)
    second = parse_int(hi_token, lo, hi)
    if first is None or second is None:
        return None
    if first > second:
        return None
    return (first, second)
