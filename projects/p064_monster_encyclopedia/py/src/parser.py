"""Line tokenizer plus strict unsigned integer and word validation."""

NAME_MAX = 31
FAMILY_MAX = 15
WEAK_MAX = 15

FIELD_NAMES = ("name", "family", "tier", "hp", "atk", "def", "reward", "weakness")
SORT_MODES = ("threat", "reward", "tier", "name", "id")


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    tokens = line.split()
    return tokens


def parse_uint(token):
    """Return a non-negative int for a digit-only token, else None."""
    if not token:
        return None
    if len(token) > 6:
        return None
    total = 0
    for ch in token:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
    return total


def in_range(value, low, high):
    """Guard for inclusive integer ranges."""
    if value is None:
        return False
    if value < low:
        return False
    if value > high:
        return False
    return True


def is_word(token, limit):
    """Validate a single word token: letters, digits and underscore only."""
    if token is None:
        return False
    size = len(token)
    if size < 1 or size > limit:
        return False
    index = 0
    while index < size:
        ch = token[index]
        allow = ch.isalpha() or ch.isdigit() or ch == "_"
        if not allow:
            return False
        index += 1
    return True


def is_field(name):
    """True when name is an updatable monster field."""
    for field in FIELD_NAMES:
        if field == name:
            return True
    return False


def field_bounds(field):
    """Return inclusive (low, high) bounds for a numeric field."""
    if field == "tier":
        return (1, 10)
    if field == "hp":
        return (1, 99999)
    if field == "atk":
        return (0, 9999)
    if field == "def":
        return (0, 9999)
    if field == "reward":
        return (0, 9999)
    return (0, 0)


def field_word_limit(field):
    """Return the maximum token length for a textual field."""
    if field == "name":
        return NAME_MAX
    if field == "family":
        return FAMILY_MAX
    if field == "weakness":
        return WEAK_MAX
    return 0


def is_sort_mode(mode):
    """Validate the SEARCH ordering mode."""
    for known in SORT_MODES:
        if known == mode:
            return True
    return False
