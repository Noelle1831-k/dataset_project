"""Line tokenizer and argument validation helpers."""

MAX_ID_LEN = 16
MAX_NAME_LEN = 32


def tokenize(line):
    if line is None:
        return []
    return line.split()


def is_digit(ch):
    return "0" <= ch <= "9"


def parse_int(text):
    """Return (ok, value). Accepts an optional sign followed by digits only."""
    if text is None or text == "":
        return False, 0
    start = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        start = 1
    elif text[0] == "+":
        start = 1
    if start >= len(text):
        return False, 0
    total = 0
    for i in range(start, len(text)):
        ch = text[i]
        if not is_digit(ch):
            return False, 0
        total = total * 10 + (ord(ch) - 48)
        if total > 100000000:
            return False, 0
    return True, sign * total


def is_word_char(ch):
    if ch >= "0" and ch <= "9":
        return True
    if ch >= "a" and ch <= "z":
        return True
    if ch >= "A" and ch <= "Z":
        return True
    return ch == "_" or ch == "-"


def valid_id(text):
    if text is None or len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not is_word_char(ch):
            return False
    return True


def valid_name(text):
    if text is None or len(text) < 1 or len(text) > MAX_NAME_LEN:
        return False
    first = text[0]
    if not ((first >= "a" and first <= "z") or (first >= "A" and first <= "Z")):
        return False
    for ch in text[1:]:
        if not is_word_char(ch):
            return False
    return True


def in_range(value, low, high):
    if value < low:
        return False
    if value > high:
        return False
    return True


def parse_command(line):
    """Return (verb, args) with verb uppercased, or (None, []) when blank."""
    tokens = tokenize(line)
    if len(tokens) == 0:
        return None, []
    verb = tokens[0].upper()
    args = tokens[1:]
    return verb, args
