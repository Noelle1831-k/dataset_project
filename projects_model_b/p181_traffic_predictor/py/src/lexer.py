"""Line tokenization and strict scalar validation helpers."""

MAX_TOKEN = 24


def lex_line(line):
    """Return an uppercase command and raw argument tokens, or None for blank input."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def is_token(text, limit=MAX_TOKEN):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def parse_int(text):
    """Decode a non-negative base-10 integer; reject signs, junk, and huge literals."""
    if not text or len(text) > 12 or not text.isdigit():
        return None
    return int(text, 10)


def in_range(value, low, high):
    return value is not None and low <= value <= high


def parse_hour(text):
    value = parse_int(text)
    if not in_range(value, 0, 23):
        return None
    return value


def parse_field(text):
    field = text.lower()
    if field in ("volume", "capacity", "freeflow", "status"):
        return field
    return None


def parse_status(text):
    status = text.upper()
    if status in ("OPEN", "CLOSED"):
        return status
    return None


def parse_bounded(text, low, high):
    """Return (value, error) where error is None, BAD_INT, or BAD_RANGE."""
    value = parse_int(text)
    if value is None:
        return None, "BAD_INT"
    if not in_range(value, low, high):
        return value, "BAD_RANGE"
    return value, None
