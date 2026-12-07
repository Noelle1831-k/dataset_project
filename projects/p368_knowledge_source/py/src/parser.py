"""Lexical and numeric parsing helpers shared by the command modules."""


def split_line(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
        if len(token) == 1:
            return None
    for index in range(start, len(token)):
        if token[index] < "0" or token[index] > "9":
            return None
    return int(token)


def valid_id(token):
    if len(token) < 1 or len(token) > 24:
        return False
    for char in token:
        if char.isalnum() or char == "_" or char == "-":
            continue
        return False
    return True


def valid_text(token, limit):
    if len(token) < 1 or len(token) > limit:
        return False
    for char in token:
        code = ord(char)
        if code < 33 or code > 126:
            return False
    return True


def lower_ascii(text):
    pieces = []
    for char in text:
        if "A" <= char <= "Z":
            pieces.append(chr(ord(char) + 32))
        else:
            pieces.append(char)
    return "".join(pieces)


def contains_text(haystack, needle):
    return needle in lower_ascii(haystack)


def in_range(value, low, high):
    return value is not None and low <= value <= high
