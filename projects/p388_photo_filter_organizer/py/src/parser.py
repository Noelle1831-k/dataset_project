"""Line tokenizer and strict scalar validators for the filter organizer."""

MAX_TOKENS = 16


def tokenize(line):
    """Split a protocol line on ASCII whitespace; blank lines yield []."""
    return line.strip().split()


def parse_int(text):
    """Parse a base-10 integer strictly, returning None on malformed input."""
    if text is None or text == "":
        return None
    start = 0
    if text[0] in "+-":
        start = 1
    if start == len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(text)
    except ValueError:
        return None


def valid_token(text, limit):
    """Accept compact ASCII identifiers used for names and categories."""
    if text is None or len(text) == 0 or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def valid_tag(text):
    return valid_token(text, 16)


def parse_tags(text):
    """Return (tags, error); the sentinel '-' denotes an empty tag set."""
    if text == "-":
        return [], None
    if text == "" or len(text) > 127:
        return None, "ERR TAGS"
    parts = text.split(",")
    if len(parts) > 6:
        return None, "ERR TAGS"
    tags = []
    for part in parts:
        if not valid_tag(part):
            return None, "ERR TAGS"
        if part in tags:
            return None, "ERR TAGS"
        tags.append(part)
    return tags, None


def join_tags(tags):
    """Render a tag list in its canonical wire representation."""
    if not tags:
        return "-"
    return ",".join(tags)


def within_range(value, low, high):
    return value is not None and low <= value <= high
