"""Line tokenizer and strict scalar decoders for the Shape Twist protocol."""

INT_MIN = -2147483648
INT_MAX = 2147483647


def tokenize(line):
    """Split a stripped input line on any run of whitespace."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def decode_pairs(tokens):
    """Decode key=value tokens into a dict, rejecting malformed duplicates."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            return None
        if key != key.lower():
            return None
        pairs[key] = value
    return pairs


def parse_int(value, low, high):
    """Parse a decimal integer inside an inclusive range or return None."""
    if not value:
        return None
    body = value[1:] if value[0] == "-" else value
    if not body or not body.isascii() or not body.isdigit():
        return None
    number = int(value)
    if number < INT_MIN or number > INT_MAX:
        return None
    if number < low or number > high:
        return None
    return number


def parse_id(value):
    """Accept a compact uppercase puzzle-piece identifier."""
    if not value or len(value) > 12:
        return None
    if not value.isascii():
        return None
    for char in value:
        if not (char.isupper() or char.isdigit() or char == "_"):
            return None
    return value
