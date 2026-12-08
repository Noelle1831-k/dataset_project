"""Line tokenizer and strict primitive decoders for the dungeon protocol."""

MAX_TOKENS = 12
MAX_LINE = 512


def tokenize(line):
    """Split a protocol line, returning None for empty or oversized input."""
    if len(line) > MAX_LINE:
        return None
    parts = line.strip().split()
    if not parts or len(parts) > MAX_TOKENS:
        return None
    return parts


def unpack_pairs(tokens, allowed, required):
    """Decode key=value tokens into a dict, rejecting duplicates and unknowns."""
    if len(tokens) > len(allowed) + 1:
        return None
    values = {}
    for token in tokens:
        pair = split_pair(token)
        if pair is None:
            return None
        key, value = pair
        if key not in allowed or key in values:
            return None
        values[key] = value
    for key in required:
        if key not in values:
            return None
    return values


def split_pair(token):
    """Decode one key=value token; keys are folded to lower case."""
    if "=" not in token:
        return None
    key, value = token.split("=", 1)
    if not key or not value or "=" in value:
        return None
    return key.lower(), value


def to_int(text, low, high):
    """Parse an ASCII decimal integer inside an inclusive range."""
    if not text or len(text) > 12:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for char in text[start:]:
        if char < "0" or char > "9":
            return None
    try:
        number = int(text, 10)
    except ValueError:
        return None
    if number < low or number > high:
        return None
    return number


def normalized(value):
    """Lower-case an enumerated token without changing identifiers."""
    return value.lower()


def command_of(tokens, allowed):
    """Return a folded command when it belongs to the supplied command table."""
    if not tokens:
        return None
    command = tokens[0].upper()
    return command if command in allowed else None
