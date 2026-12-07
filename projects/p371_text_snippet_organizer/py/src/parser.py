"""Line tokenizer, strict integer parsing and field validators."""

MAX_ID_LEN = 12
MAX_TAG_LEN = 10
MAX_LANG_LEN = 6
INT_LIMIT = 1000000000


def tokenize(line):
    return line.split()


def parse_int(text):
    if text is None or len(text) == 0 or len(text) > 9:
        return None
    start = 0
    if text[0] == '+' or text[0] == '-':
        start = 1
        if len(text) == 1:
            return None
    for i in range(start, len(text)):
        if text[i] < '0' or text[i] > '9':
            return None
    value = 0
    for i in range(start, len(text)):
        value = value * 10 + (ord(text[i]) - 48)
    if start == 1 and text[0] == '-':
        value = -value
    if value > INT_LIMIT or value < -INT_LIMIT:
        return None
    return value


def check_name(text, max_len):
    if text is None or len(text) == 0 or len(text) > max_len:
        return False
    for ch in text:
        if ch >= 'a' and ch <= 'z':
            continue
        if ch >= '0' and ch <= '9':
            continue
        if ch == '_' or ch == '-':
            continue
        return False
    return True


def valid_id(text):
    return check_name(text, MAX_ID_LEN)


def valid_tag(text):
    return check_name(text, MAX_TAG_LEN)


def valid_lang(text):
    if text is None or len(text) < 2 or len(text) > MAX_LANG_LEN:
        return False
    for ch in text:
        if ch < 'a' or ch > 'z':
            return False
    return True


def valid_text(text, max_len):
    if text is None or len(text) == 0 or len(text) > max_len:
        return False
    for ch in text:
        code = ord(ch)
        if code < 32 or code > 126:
            return False
    return True


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high
