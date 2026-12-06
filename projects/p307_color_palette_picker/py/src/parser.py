"""Tokenizing and primitive validation helpers for the palette CLI."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
HEX_DIGITS = "0123456789abcdef"


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_identifier(token):
    if not token or len(token) > 16:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def parse_int(token, low, high):
    """Strict signed decimal parse restricted to [low, high]; None on failure."""
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token, 10)
    if value < low or value > high:
        return None
    return value


def digit_value(ch):
    code = ord(ch)
    if 48 <= code <= 57:
        return code - 48
    if 97 <= code <= 102:
        return code - 87
    if 65 <= code <= 70:
        return code - 55
    return -1


def parse_hex(token):
    """Return an (r, g, b) tuple or None when the token is not a color."""
    body = token[1:] if token.startswith("#") else token
    if len(body) != 6:
        return None
    for ch in body:
        if digit_value(ch) < 0:
            return None
    r = digit_value(body[0]) * 16 + digit_value(body[1])
    g = digit_value(body[2]) * 16 + digit_value(body[3])
    b = digit_value(body[4]) * 16 + digit_value(body[5])
    return (r, g, b)


def format_hex(color):
    r, g, b = color
    return "#" + to_hex_pair(r) + to_hex_pair(g) + to_hex_pair(b)


def to_hex_pair(value):
    clamped = value if value >= 0 else 0
    if clamped > 255:
        clamped = 255
    return HEX_DIGITS[clamped >> 4] + HEX_DIGITS[clamped & 15]


def trunc_div(numerator, denominator):
    """Integer division truncating toward zero; denominator must be positive."""
    if denominator <= 0:
        return 0
    magnitude = abs(numerator) // denominator
    return magnitude if numerator >= 0 else -magnitude
