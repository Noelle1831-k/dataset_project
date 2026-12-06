"""Token and scalar validation helpers for the NoteArchiver protocol."""

MAX_ID = 1000000000
MAX_SCORE = 100
NAME_LIMIT = 20


def tokenize(line):
    """Split a protocol line into non-empty whitespace-delimited tokens."""
    return line.strip().split()


def parse_uint(token):
    """Parse a non-negative decimal integer, rejecting signs and overflow."""
    if not token:
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value > MAX_ID:
        return None
    return value


def parse_id(token):
    """Parse a positive note id."""
    value = parse_uint(token)
    if value is None or value <= 0:
        return None
    return value


def valid_name(token):
    """Accept short ASCII notebook/tag labels."""
    if not token or len(token) > NAME_LIMIT:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-")):
            return False
    return True


def score_in_range(value):
    """Check the inclusive score domain after syntax validation."""
    return 0 <= value <= MAX_SCORE
