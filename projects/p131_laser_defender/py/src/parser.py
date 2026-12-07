MAX_ID_LEN = 12
MAX_COORD = 100
MAX_STEP = 5
VALID_KINDS = ("E", "O", "P")


def tokenize(line):
    """Split one protocol line into stripped, non-empty tokens."""
    return line.strip().split()


def parse_int(text, low, high):
    """Parse a bounded base-10 integer or return None."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    """Accept a compact identifier made of ASCII letters, digits, underscore."""
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return None
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return None
    return text


def parse_kind(text):
    """Return a canonical entity kind, else None."""
    if text not in VALID_KINDS:
        return None
    return text


def parse_coord(text):
    return parse_int(text, -MAX_COORD, MAX_COORD)


def parse_step(text):
    return parse_int(text, -MAX_STEP, MAX_STEP)
