"""Token and field validation helpers for the culture protocol."""

KINDS = ("food", "fashion", "tradition", "music")
FIELDS = ("title", "region", "kind", "quality", "popularity", "visits")


def tokenize(line):
    if line is None:
        return []
    return line.strip().split()


def valid_id(text):
    if not text or len(text) > 20:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def valid_title(text):
    return bool(text) and len(text) <= 40


def valid_region(text):
    if not text or len(text) > 20:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def is_kind(text):
    return text in KINDS


def parse_int(text):
    if not text:
        return None
    start = 0
    if text[0] == "+":
        start = 1
        if len(text) == 1:
            return None
    elif text[0] == "-":
        return None
    for i in range(start, len(text)):
        if not text[i].isdigit():
            return None
    try:
        return int(text)
    except ValueError:
        return None


def parse_quality(text):
    value = parse_int(text)
    if value is None:
        return ("ERR", "BAD_INT")
    if value < 0 or value > 100:
        return ("ERR", "RANGE")
    return ("OK", value)


def parse_visits(text):
    value = parse_int(text)
    if value is None:
        return ("ERR", "BAD_INT")
    if value < 0 or value > 1000000000:
        return ("ERR", "RANGE")
    return ("OK", value)


def parse_filter_region(text):
    if text == "*":
        return ("OK", "*")
    if not valid_region(text):
        return ("ERR", "BAD_REGION")
    return ("OK", text)


def parse_kind_filter(text):
    if text == "*" or is_kind(text):
        return ("OK", text)
    return ("ERR", "BAD_KIND")


def parse_count(text, upper):
    value = parse_int(text)
    if value is None:
        return ("ERR", "BAD_INT")
    if value < 0 or value > upper:
        return ("ERR", "RANGE")
    return ("OK", value)
