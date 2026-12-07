"""Strict token and scalar parsing helpers for the thumbnail protocol."""

COMMAND_WORDS = ("CREATE", "ADD", "FILTER", "REMOVE", "EXPORT", "QUERY", "UNDO", "QUIT")


def split_line(line):
    return line.split()


def valid_id(text):
    if len(text) < 1 or len(text) > 15:
        return False
    for ch in text:
        if ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-"):
            continue
        return False
    return True


def parse_uint(text, low, high):
    if not text or any(ch < "0" or ch > "9" for ch in text):
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_color(text):
    if len(text) != 7 or text[0] != "#":
        return None
    digits = "0123456789abcdefABCDEF"
    for ch in text[1:]:
        if ch not in digits:
            return None
    return (int(text[1:3], 16), int(text[3:5], 16), int(text[5:7], 16))


def parse_kind(text):
    if text == "text" or text == "shape":
        return text
    return None


def parse_format(text):
    if text == "png" or text == "jpg" or text == "webp":
        return text
    return None


def parse_filter(text):
    names = ("grayscale", "warm", "cool", "bright", "contrast", "vintage")
    if text in names:
        return text
    return None


def parse_label(text):
    if text is None:
        return None
    if len(text) < 1 or len(text) > 16:
        return None
    for ch in text:
        if ord(ch) < 33 or ord(ch) > 126:
            return None
    return text


def parse_number(text):
    if not text or any(ch < "0" or ch > "9" for ch in text):
        return None
    return int(text)
