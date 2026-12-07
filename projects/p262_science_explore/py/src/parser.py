"""Line tokenization and strict scalar validation for the lab engine."""

FIELDS = ("PHYS", "CHEM", "BIO")


def split_line(line):
    """Return whitespace-separated command tokens."""
    return line.strip().split()


def field_index(text):
    """Map a canonical field name to a stable integer code."""
    for idx, name in enumerate(FIELDS):
        if text == name:
            return idx
    return -1


def field_name(code):
    """Map a valid field code back to its output spelling."""
    if 0 <= code < len(FIELDS):
        return FIELDS[code]
    return "ALL"


def valid_id(text):
    """Accept short non-empty identifiers made of letters, digits, _ or -."""
    if not text or len(text) > 24:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def parse_bounded(text, low, high):
    """Parse a decimal integer, returning None when malformed or out of range."""
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value
