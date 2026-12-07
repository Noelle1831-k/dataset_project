import re

ID_PATTERN = re.compile(r"^[A-Za-z0-9_-]+$")


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(text):
    if text is None or text == "":
        raise ValueError("empty integer")
    index = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        index = 1
    elif text[0] == "+":
        index = 1
    if index >= len(text):
        raise ValueError("missing digits")
    digits = 0
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            raise ValueError("bad digit")
        value = value * 10 + (ord(ch) - 48)
        digits += 1
        if value > 2147483648:
            raise ValueError("overflow")
        index += 1
    if digits == 0:
        raise ValueError("missing digits")
    value *= sign
    if value < -2147483648 or value > 2147483647:
        raise ValueError("overflow")
    return value


def valid_id(value):
    return 1 <= len(value) <= 24 and ID_PATTERN.match(value) is not None


def valid_title(value):
    return 1 <= len(value) <= 40 and not any(ch.isspace() for ch in value)


def parse_signed(tokens, index):
    if index >= len(tokens):
        raise ValueError("missing argument")
    return parse_int(tokens[index])
