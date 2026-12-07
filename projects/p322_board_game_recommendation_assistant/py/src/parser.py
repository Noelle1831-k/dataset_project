"""Line tokenizer, integer scanning and field validators."""

MAX_ID_LEN = 20
MAX_NAME_LEN = 31
MAX_THEME_LEN = 20
MAX_INT_MAGNITUDE = 1000000000

F_NAME = 1
F_MINP = 2
F_MAXP = 3
F_DUR = 4
F_CX = 5
F_RATING = 6
F_THEME = 7

FIELD_BY_TOKEN = {
    "name": F_NAME,
    "minp": F_MINP,
    "maxp": F_MAXP,
    "dur": F_DUR,
    "cx": F_CX,
    "rating": F_RATING,
    "theme": F_THEME,
}


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.split()


def is_ident(text):
    """Identify the ASCII-only key alphabet used for game identifiers."""
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        code = ord(ch)
        if not (48 <= code <= 57 or 65 <= code <= 90 or 97 <= code <= 122):
            if ch != "_" and ch != "-":
                return False
    return True


def is_word(text, limit):
    """Accept a printable ASCII token with no embedded whitespace."""
    if len(text) < 1 or len(text) > limit:
        return False
    for ch in text:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def parse_int(text):
    """Return the signed integer value, or None when the token is not numeric."""
    if text == "":
        return None
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_INT_MAGNITUDE:
            return None
    return sign * value


def field_id(token):
    """Map an update field name to its numeric id, 0 when unknown."""
    return FIELD_BY_TOKEN.get(token, 0)


def abs_int(value):
    """Absolute value without relying on signed division semantics."""
    if value < 0:
        return -value
    return value
