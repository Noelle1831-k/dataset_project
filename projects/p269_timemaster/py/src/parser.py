"""Line tokenizer and strict scalar validators for the TimeMaster engine."""

ID_MAX = 16
TAG_MAX = 12


def is_blank(line):
    """True when the line carries no meaningful token."""
    for ch in line:
        if ch not in " \t\r\n":
            return False
    return True


def tokenize(line):
    """Split a protocol line on any run of blanks."""
    return line.split()


def is_ident(text, limit):
    """Accept 1..limit chars of [A-Za-z0-9_] only."""
    if len(text) == 0 or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalpha() or ch.isdigit() or ch == "_"):
            return False
    return True


def is_id(text):
    return is_ident(text, ID_MAX)


def is_tag(text):
    return is_ident(text, TAG_MAX)


def parse_int(text, lo, hi):
    """Strict decimal parse; returns (value, ok) with ok False outside [lo, hi]."""
    if len(text) == 0 or len(text) > 10:
        return (0, False)
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0 or len(body) > 9:
        return (0, False)
    for ch in body:
        if ch < "0" or ch > "9":
            return (0, False)
    value = int(body)
    if text[0] == "-":
        value = -value
    if value < lo or value > hi:
        return (0, False)
    return (value, True)


def parse_tag_filter(text):
    """Tag filter: either the wildcard '*' or a valid tag token."""
    if text == "*":
        return ("*", True)
    if is_tag(text):
        return (text, True)
    return ("", False)
