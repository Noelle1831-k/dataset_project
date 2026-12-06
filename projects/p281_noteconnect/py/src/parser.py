"""Token, integer and field validation helpers for NoteConnect."""

MAX_ID = 1000000000
MIN_SCORE = -1000
MAX_SCORE = 1000
MAX_TEXT = 32


def split_tokens(line):
    """Split a protocol line on arbitrary ASCII whitespace."""
    return line.strip().split()


def parse_strict_int(token):
    """Parse an optional-sign decimal integer without accepting odd forms."""
    if not token:
        return None
    start = 0
    if token[0] == "-":
        if len(token) == 1:
            return None
        start = 1
    elif token[0] == "+":
        if len(token) == 1:
            return None
        start = 1
    digits = token[start:]
    if not digits:
        return None
    for char in digits:
        if char < "0" or char > "9":
            return None
    return int(token)


def parse_id(token):
    """Return a valid note id or None."""
    value = parse_strict_int(token)
    if value is None or value < 1 or value > MAX_ID:
        return None
    return value


def parse_score(token):
    """Return a valid bounded score or None."""
    value = parse_strict_int(token)
    if value is None or value < MIN_SCORE or value > MAX_SCORE:
        return None
    return value


def parse_positive(token):
    """Return a positive query limit, capped to keep arithmetic safe."""
    value = parse_strict_int(token)
    if value is None or value < 1 or value > 1000000:
        return None
    return value


def valid_text(token):
    """A text field is a short non-empty ASCII word."""
    if len(token) < 1 or len(token) > MAX_TEXT:
        return False
    for char in token:
        if char.isalnum():
            continue
        if char in "_-.":
            continue
        return False
    return True


def parse_note_fields(tokens):
    """Validate the four arguments shared by ADD and UPDATE."""
    note_id = parse_id(tokens[0])
    if note_id is None:
        return None, "ERR ID"
    if not valid_text(tokens[1]):
        return None, "ERR TITLE"
    if not valid_text(tokens[2]):
        return None, "ERR TAG"
    score = parse_score(tokens[3])
    if score is None:
        return None, "ERR SCORE"
    return (note_id, tokens[1], tokens[2], score), None
