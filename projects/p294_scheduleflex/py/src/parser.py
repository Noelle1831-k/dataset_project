"""Line tokenizer and strict primitive parsers for ScheduleFlex."""

MAX_ID_LEN = 16
MAX_TITLE_LEN = 24
MAX_INT_TEXT = 12


def tokenize(line):
    return line.strip().split()


def is_valid_id(text):
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if "A" <= ch <= "Z" or "a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_":
            continue
        return False
    return True


def is_valid_title(text):
    if len(text) < 1 or len(text) > MAX_TITLE_LEN:
        return False
    for ch in text:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def parse_int(text, low, high):
    """Return the exact integer, or None when the token is not a clean int."""
    if len(text) == 0 or len(text) > MAX_INT_TEXT:
        return None
    index = 0
    if text[0] == "+" or text[0] == "-":
        index = 1
        if index >= len(text):
            return None
    while index < len(text):
        if text[index] < "0" or text[index] > "9":
            return None
        index += 1
    value = int(text)
    if value < low or value > high:
        return None
    return value


def arity(tokens, expected):
    return len(tokens) - 1 == expected


def command_of(tokens):
    if len(tokens) == 0:
        return ""
    return tokens[0]
