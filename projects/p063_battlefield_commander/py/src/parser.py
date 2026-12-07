"""Line tokenizer and strict scalar validators for the commander CLI."""

KINDS = ("INF", "CAV", "ARC")
SECTORS = 9


def fail(code):
    return "ERR " + code


def tokenize(line):
    line = line.strip()
    if not line:
        return []
    return line.split()


def parse_int(token, low, high):
    if token is None:
        return None
    text = token.strip()
    if not text:
        return None
    if text[0] in "+-":
        digits = text[1:]
    else:
        digits = text
    if not digits or not digits.isdigit():
        return None
    value = int(text, 10)
    if value < low or value > high:
        return None
    return value


def parse_id(token):
    if token is None or len(token) < 1 or len(token) > 16:
        return None
    first = token[0]
    if first < "a" or first > "z":
        return None
    for ch in token[1:]:
        if not (ch.islower() or ch.isdigit() or ch == "_"):
            return None
    return token


def parse_kind(token):
    if token in KINDS:
        return token
    return None


def parse_sector(token):
    return parse_int(token, 0, SECTORS - 1)


def expect_count(tokens, count):
    return len(tokens) == count
