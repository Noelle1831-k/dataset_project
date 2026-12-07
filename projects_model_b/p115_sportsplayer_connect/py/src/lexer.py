"""Line tokenizer and strict scalar decoders for the athlete engine."""

SPORTS = ("basketball", "cycling", "running", "soccer", "tennis")
FIELDS = ("name", "sport", "skill", "avail")
SORTS = ("skill", "avail", "id")


def tokenize(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(raw, low, high):
    """Decode a canonical non-negative decimal integer within bounds."""
    if not raw or not raw.isdigit() or len(raw) > 9:
        return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def parse_assignment(token):
    """Decode one field=value assignment, rejecting unknown fields."""
    if token.count("=") != 1:
        return None
    field, value = token.split("=", 1)
    if field not in FIELDS or not value:
        return None
    return field, value


def is_name(raw):
    """Names are short ASCII words so the protocol remains unambiguous."""
    return 1 <= len(raw) <= 16 and raw.isascii() and raw.isalpha()


def is_sport(raw):
    """Sports come from a fixed, lowercase domain vocabulary."""
    return raw in SPORTS


def parse_limit(raw):
    """Filter limits are bounded to keep output finite."""
    return parse_int(raw, 1, 50)
