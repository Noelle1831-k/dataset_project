"""Line tokenizer and strict decimal integer parsing helpers."""

ERR_ARGS = "ERR ARGS"

DIGITS = "0123456789"
LIMIT = 1000000000


def tokenize(line):
    return line.strip().split()


def is_blank(line):
    return line.strip() == ""


def parse_int(text):
    """Parse a strictly decimal integer or return None when malformed."""
    if text is None or text == "":
        return None
    body = text
    negative = False
    if body[0] == "-":
        negative = True
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    if value > LIMIT:
        return None
    if negative:
        return -value
    return value


def parse_uint(text):
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_bound(text, lo, hi):
    value = parse_int(text)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def join_title(parts, head):
    if len(parts) <= head:
        return ""
    return " ".join(parts[head:]).strip()


def valid_title(title):
    if title == "":
        return False
    if len(title) > 64:
        return False
    for ch in title:
        if ch < " ":
            return False
    return True


def need_args(parts, count):
    if len(parts) < count:
        return False
    return True
