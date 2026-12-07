"""Token and integer parsing helpers for the skill-tree CLI."""


def split_line(line):
    return line.strip().split()


def parse_int(text):
    """Return an int, or None for a malformed signed decimal token."""
    if text is None or len(text) == 0:
        return None
    body = text
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - ord("0"))
        if value > 1000000000:
            return None
    return sign * value


def parse_range(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_name(text):
    if text is None or len(text) == 0 or len(text) > 32:
        return False
    for ch in text:
        if ch in " \t\r\n":
            return False
    return True
