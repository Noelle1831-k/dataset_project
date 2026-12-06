"""Line tokenizer and strict scalar argument parsers."""

NAME_MAX = 40
SEV_MIN = 0
SEV_MAX = 10
DUR_MIN = 0
DUR_MAX = 100000


def tokenize(line):
    """Split a raw protocol line into non-empty tokens."""
    return [tok for tok in line.strip().split(" ") if tok != ""]


def is_token(text):
    """True when text is a non-empty identifier-safe token."""
    if text is None or text == "":
        return False
    if len(text) > NAME_MAX:
        return False
    for ch in text:
        if ch.isalpha() and ch.isascii():
            continue
        if ch.isdigit() and ch.isascii():
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_int(text, lo, hi):
    """Parse an integer inside [lo, hi]; return None when invalid."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-" or body[0] == "+":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if not (ch.isdigit() and ch.isascii()):
            return None
    value = sign * int(body)
    if value < lo or value > hi:
        return None
    return value


def parse_positive(text):
    """Parse a strictly positive id-style integer."""
    return parse_int(text, 1, 1000000000)


def parse_filter(text):
    """Normalise an optional filter token; None means invalid."""
    if text is None:
        return "ACTIVE"
    upper = text.upper()
    if upper == "ACTIVE" or upper == "RESOLVED" or upper == "ALL":
        return upper
    return None
