"""Line tokenizer and strict integer/identifier validation helpers."""

MAX_INT = 1000000000
ID_MAX_LEN = 16


def split_line(line):
    return line.strip().split()


def parse_int(text):
    if text is None or len(text) == 0:
        return None
    start = 0
    if text[0] == '-':
        start = 1
    if start >= len(text):
        return None
    for index in range(start, len(text)):
        ch = text[index]
        if ch < '0' or ch > '9':
            return None
    value = int(text)
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None:
        return None, 'BAD_INT'
    if value < low or value > high:
        return None, 'BAD_RANGE'
    return value, None


def valid_id(text):
    if text is None:
        return False
    size = len(text)
    if size == 0 or size > ID_MAX_LEN:
        return False
    for ch in text:
        if ch == '_':
            continue
        if 'a' <= ch <= 'z':
            continue
        if 'A' <= ch <= 'Z':
            continue
        if '0' <= ch <= '9':
            continue
        return False
    return True


def parse_id(text):
    if not valid_id(text):
        return None, 'BAD_ID'
    return text, None
