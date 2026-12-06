"""Strict line-protocol token and integer parsing helpers."""

TYPE_NAMES = ("HAB", "MINE", "SOLAR", "FARM", "LAB")
PLANET_NAMES = ("TERRA", "MARS", "EUROPA")


def tokenize(line):
    """Split a protocol line on arbitrary ASCII whitespace."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def normalize_word(text):
    """Commands, planets and structure types are case-insensitive."""
    return text.upper()


def parse_integer(text):
    """Parse a signed decimal token without accepting partial numeric text."""
    if not text:
        return None
    negative = text[0] == "-"
    body = text
    if body[0] in "+-":
        body = body[1:]
    if not body or not body.isdigit():
        return None
    value = int(body)
    if negative:
        value = -value
    if value > 1000000000 or value < -1000000000:
        return None
    return value


def parse_bounded(text, low, high):
    """Return a bounded integer or None for syntax and range failures alike."""
    value = parse_integer(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def type_index(name):
    """Map a normalized type name to its canonical index."""
    upper = normalize_word(name)
    for index, candidate in enumerate(TYPE_NAMES):
        if upper == candidate:
            return index
    return -1


def is_planet(name):
    """Validate a planet name after case normalization."""
    return normalize_word(name) in PLANET_NAMES


def command_name(tokens):
    """Return a normalized command token, or an empty string."""
    if not tokens:
        return ""
    return normalize_word(tokens[0])
