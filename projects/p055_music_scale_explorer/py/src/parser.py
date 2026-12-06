"""Line tokenizer and strict integer / identifier validation helpers."""

DIGITS = "0123456789"
ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"


def tokenize(line):
    """Split a raw input line on arbitrary whitespace into a token list."""
    tokens = []
    for part in line.split():
        tokens.append(part)
    return tokens


def is_digit_text(text):
    """True when text is a non-empty run of ASCII decimal digits."""
    if not text:
        return False
    for ch in text:
        if ch not in DIGITS:
            return False
    return True


def parse_int(token):
    """Parse an optionally signed ASCII integer, or return None."""
    if not token:
        return None
    body = token
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not is_digit_text(body):
        return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def is_ident(token, max_len):
    """Validate an identifier: bounded length, allowed chars, alnum lead."""
    if not token or len(token) > max_len:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return token[0] != "_" and token[0] in ID_CHARS


def parse_degrees(token):
    """Parse a comma separated degree list; None when malformed."""
    if not token:
        return None
    values = []
    for chunk in token.split(","):
        num = parse_int(chunk)
        if num is None:
            return None
        values.append(num)
    return values


def check_degrees(values):
    """Validate ordering / range / count of a degree list."""
    if len(values) < 3 or len(values) > 8:
        return False
    if values[0] != 0:
        return False
    prev = values[0]
    for idx in range(1, len(values)):
        cur = values[idx]
        if cur < 0 or cur > 11:
            return False
        if cur <= prev:
            return False
        prev = cur
    return True
