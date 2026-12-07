"""Token parsing and domain validation for NotebookMind."""

KINDS = ("idea", "map", "flow", "diagram")
FIELDS = ("page", "kind", "color", "label", "weight")


def split_line(line):
    parts = line.strip().split()
    if not parts:
        return "", []
    return parts[0].upper(), parts[1:]


def parse_int(text, low, high):
    if text is None or text == "":
        return None
    if text[0] in "+-":
        if text[0] == "-":
            return None
        text = text[1:]
    if not text or not text.isdigit():
        return None
    if len(text) > 6:
        return None
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
    if value < low or value > high:
        return None
    return value


def is_token(text, limit=24):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def valid_kind(text):
    for kind in KINDS:
        if text == kind:
            return True
    return False


def arg_count(tokens, expected):
    return len(tokens) == expected


def validate_idea(page, kind, color, label, weight):
    if parse_int(page, 1, 999) is None:
        return False
    if not valid_kind(kind):
        return False
    if not is_token(color):
        return False
    if not is_token(label):
        return False
    if parse_int(weight, 1, 100) is None:
        return False
    return True


def validate_field(field, value):
    if field == "page":
        return parse_int(value, 1, 999) is not None
    if field == "kind":
        return valid_kind(value)
    if field in ("color", "label"):
        return is_token(value)
    if field == "weight":
        return parse_int(value, 1, 100) is not None
    return False
