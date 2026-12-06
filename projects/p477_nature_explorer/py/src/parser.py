"""Strict, shared line and value parsing for the nature journal."""

KINDS = ("plant", "animal", "fungus", "bird")
HABITATS = ("forest", "meadow", "wetland", "mountain", "coast")
FIELDS = ("kind", "habitat", "rarity", "count", "name")
MAX_INT = 1000000000


def tokenize(line):
    """Split a protocol line on arbitrary runs of ASCII whitespace."""
    return line.strip().split()


def parse_int(text):
    """Parse an optionally negative decimal integer without overflow."""
    if not text:
        return None
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        return None
    total = 0
    for pos in range(start, len(text)):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > MAX_INT:
            return None
    return -total if start == 1 else total


def valid_name(text):
    """Names are short, printable, whitespace-free identifier-like tokens."""
    if len(text) < 1 or len(text) > 32:
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z")
                or ("0" <= ch <= "9") or ch == "_" or ch == "-"):
            return False
    return True


def is_kind(text):
    return text in KINDS


def is_habitat(text):
    return text in HABITATS


def is_field(text):
    return text in FIELDS


def parse_id(text):
    """Return a positive numeric ID or None for malformed/non-positive input."""
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_rarity(text):
    value = parse_int(text)
    if value is None or value < 1 or value > 100:
        return None
    return value


def parse_count(text):
    value = parse_int(text)
    if value is None or value < 1 or value > 999:
        return None
    return value


def parse_limit(text):
    value = parse_int(text)
    if value is None or value < 1 or value > 10000:
        return None
    return value


def parse_threshold(text):
    value = parse_int(text)
    if value is None or value < 0 or value > 100:
        return None
    return value
