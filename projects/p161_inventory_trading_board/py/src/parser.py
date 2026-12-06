"""Strict token and integer parsing helpers for the trading board."""

MAX_WORD = 64
MAX_VALUE = 1000000000


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.strip().split()


def parse_int(token):
    """Parse an optionally signed decimal integer with no junk characters."""
    if token is None or token == "":
        return None
    pos = 0
    sign = 1
    if token[0] == "+" or token[0] == "-":
        if token[0] == "-":
            sign = -1
        pos = 1
    if pos >= len(token):
        return None
    value = 0
    while pos < len(token):
        ch = token[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000000000000:
            return None
        pos += 1
    return sign * value


def valid_word(token):
    """Accept a compact printable protocol token as an identifier or name."""
    if token is None:
        return False
    if len(token) < 1 or len(token) > MAX_WORD:
        return False
    for ch in token:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def bounded(token, low, high):
    """Parse a token and enforce an inclusive numeric domain."""
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def lower_ascii(text):
    """Lowercase ASCII letters without locale-dependent behavior."""
    out = []
    for ch in text:
        if "A" <= ch <= "Z":
            out.append(chr(ord(ch) + 32))
        else:
            out.append(ch)
    return "".join(out)


def is_blank(line):
    """Report whether a line contains no command tokens."""
    return len(tokenize(line)) == 0
