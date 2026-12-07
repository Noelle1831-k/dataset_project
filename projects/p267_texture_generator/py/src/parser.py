"""Line tokenizer and integer argument validation helpers."""

MAX_DIM = 64
MAX_SEED = 999999
MAX_VALUE = 255


def tokenize(line):
    """Split a protocol line on any run of blanks, dropping carriage returns."""
    clean = line.replace("\n", " ").replace("\r", " ").replace("\t", " ")
    parts = [p for p in clean.split(" ") if p != ""]
    return parts


def parse_int(text):
    """Strict signed decimal parse; returns None when the token is not an integer."""
    if text is None or text == "":
        return None
    body = text[1:] if text[0] in "+-" else text
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    sign = -1 if text[0] == "-" else 1
    return sign * int(body)


def parse_uint(text):
    """Non-negative parse used by every protocol argument."""
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def valid_id(text):
    """Identifiers are 1..16 chars of ASCII letters, digits, underscore or dash."""
    if text is None or len(text) == 0 or len(text) > 16:
        return False
    for ch in text:
        lower = "a" <= ch <= "z"
        upper = "A" <= ch <= "Z"
        digit = "0" <= ch <= "9"
        if lower or upper or digit or ch == "_" or ch == "-":
            continue
        return False
    return True


def in_range(value, low, high):
    """Inclusive range guard used by command handlers."""
    return value is not None and low <= value <= high


def clamp(value, low, high):
    """Clamp an accumulator back into the byte domain."""
    if value < low:
        return low
    if value > high:
        return high
    return value
