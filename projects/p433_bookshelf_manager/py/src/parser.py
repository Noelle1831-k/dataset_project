"""Token and scalar parsing helpers for the bookshelf protocol."""

def split_words(line):
    return line.split()


def parse_uint(text, low, high):
    if not text:
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
        if value > high:
            return None
    if value < low or value > high:
        return None
    return value


def valid_name(text):
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if ch.isascii() and (ch.isalnum() or ch in "_-"):
            continue
        return False
    return True


def join_from(tokens, start):
    return " ".join(tokens[start:])
