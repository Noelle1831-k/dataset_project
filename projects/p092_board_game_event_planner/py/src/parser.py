"""Line tokenizer and strict integer/name validation helpers."""

NAME_MIN = 1
NAME_MAX = 32
ALNUM = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    tokens = []
    buf = ""
    for ch in line:
        if ch in " \t\r\n\v\f":
            if buf:
                tokens.append(buf)
                buf = ""
        else:
            buf += ch
    if buf:
        tokens.append(buf)
    return tokens


def parse_int(text, low, high):
    """Parse an optionally signed decimal integer inside [low, high]."""
    if not text:
        return None
    body = text
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body) * sign
    if value < low or value > high:
        return None
    return value


def is_name(text):
    """Validate an identifier or title token."""
    if len(text) < NAME_MIN or len(text) > NAME_MAX:
        return False
    for ch in text:
        if ch not in ALNUM:
            return False
    return True


def date_parts_ok(value):
    """Check month/day digits of a YYYYMMDD event date."""
    month = (value // 100) % 100
    day = value % 100
    if month < 1 or month > 12:
        return False
    if day < 1 or day > 31:
        return False
    return True


def arity(tokens, want):
    """Return True when the token count matches exactly."""
    return len(tokens) == want
