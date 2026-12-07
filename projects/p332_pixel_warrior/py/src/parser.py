"""Line tokenizer and primitive validators for the Pixel Warrior CLI."""

DIGITS = "0123456789"
ID_EXTRA = "_-"
INT_LIMIT = 12


def tokenize(line):
    """Split one raw input line into whitespace separated tokens."""
    return line.split()


def parse_int(text):
    """Parse a canonical decimal integer or return None when malformed."""
    if text is None or text == "":
        return None
    body = text
    negative = False
    if body[0] == "-":
        negative = True
        body = body[1:]
    if body == "" or len(body) > INT_LIMIT:
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    if negative:
        value = -value
    return value


def in_range(value, low, high):
    """True when an already parsed integer sits inside an inclusive range."""
    if value is None:
        return False
    return low <= value <= high


def ascii_alnum(ch):
    if ch in DIGITS:
        return True
    if "a" <= ch <= "z":
        return True
    return "A" <= ch <= "Z"


def valid_id(text):
    """Enemy ids are 1..31 ascii alphanumeric characters plus _ and -."""
    if text is None or len(text) < 1 or len(text) > 31:
        return False
    for ch in text:
        if ascii_alnum(ch) or ch in ID_EXTRA:
            continue
        return False
    return True


def one_of(text, allowed):
    """Membership test used for enum-like tokens such as types and weapons."""
    if text is None:
        return False
    for item in allowed:
        if text == item:
            return True
    return False
