"""Tokenisation and primitive field parsers for the EventPlanner protocol."""

CATEGORIES = ("caterer", "photographer", "decorator", "entertainment")
EVENT_TYPES = ("wedding", "conference", "party")
NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(tok, low, high):
    """Strict ASCII signed decimal parse with an inclusive range check."""
    if tok is None or not tok:
        return None
    body = tok[1:] if tok[0] in "+-" else tok
    if not body or not body.isascii() or not body.isdigit():
        return None
    value = int(tok, 10)
    if value < low or value > high:
        return None
    return value


def parse_category(tok):
    if tok is None or tok not in CATEGORIES:
        return None
    return tok


def parse_name(tok, limit=24):
    if tok is None or len(tok) > limit:
        return None
    for ch in tok:
        if ch not in NAME_CHARS:
            return None
    return tok


def parse_tags(tok, limit=24):
    if tok is None or len(tok) > limit or not tok.isascii():
        return None
    return tok


def parse_requirements(tok):
    """Return (ok, sorted category list); '-' means no requirements."""
    if tok is None or tok == "":
        return False, []
    if tok == "-":
        return True, []
    seen = []
    for part in tok.split(","):
        if part not in CATEGORIES or part in seen:
            return False, []
        seen.append(part)
    if len(seen) > len(CATEGORIES):
        return False, []
    return True, sorted(seen)


def parse_event_type(tok):
    if tok is None or tok not in EVENT_TYPES:
        return None
    return tok
