"""Line tokenizer and strict scalar validators shared by every command."""

MAX_ABS_INT = 1000000000
VALID_ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
VALID_CAT_CHARS = "abcdefghijklmnopqrstuvwxyz-"


def split_tokens(line):
    """Split a raw protocol line on runs of ASCII whitespace."""
    tokens = []
    current = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current:
                tokens.append("".join(current))
                current = []
        else:
            current.append(ch)
    if current:
        tokens.append("".join(current))
    return tokens


def is_digits(text):
    if text == "":
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text):
    """Strict base-10 parse. Returns None when the token is not an integer."""
    if text == "" or len(text) > 12:
        return None
    negative = False
    body = text
    if body[0] == "-":
        negative = True
        body = body[1:]
        if body == "":
            return None
    if not is_digits(body):
        return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_ABS_INT:
            return None
    if negative:
        value = -value
    return value


def is_valid_id(text):
    if text == "" or len(text) > 16:
        return False
    for ch in text:
        if ch not in VALID_ID_CHARS:
            return False
    return True


def is_valid_category(text):
    if text == "" or len(text) > 12:
        return False
    for ch in text:
        if ch not in VALID_CAT_CHARS:
            return False
    return True


def div_trunc(value, denom):
    """Integer division truncating toward zero; denom must be positive."""
    if value >= 0:
        return value // denom
    return -((-value) // denom)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
