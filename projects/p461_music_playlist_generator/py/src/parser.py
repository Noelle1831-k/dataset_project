"""Line tokenizer and lexical validation helpers for the playlist engine."""

ID_LEN = 24
WORD_LEN = 32


def tokenize(line):
    return line.split()


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_alnum(ch):
    return is_digit(ch) or is_alpha(ch)


def parse_int(text):
    if not text:
        return None
    index = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        index = 1
    if index >= len(text):
        return None
    value = 0
    while index < len(text):
        ch = text[index]
        if not is_digit(ch):
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 2000000000:
            return None
        index += 1
    return sign * value


def valid_id(text):
    if not text or len(text) > ID_LEN:
        return False
    for ch in text:
        if not is_alnum(ch) and ch != "_" and ch != "-":
            return False
    return True


def valid_word(text):
    if not text or len(text) > WORD_LEN:
        return False
    for ch in text:
        if ch < "!" or ch > "~":
            return False
    return True


def int_in(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value
