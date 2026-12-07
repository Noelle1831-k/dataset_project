"""Line tokenization and strict argument decoding for the dice-tower CLI."""

MAX_INT = 2147483647


def tokenize(line):
    """Split a non-blank line and normalize the command word."""
    parts = line.strip().split()
    if not parts:
        return None
    return parts[0].upper(), parts[1:]


def decode_int(text):
    """Decode a strict base-10 integer without whitespace or exponent forms."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or len(body) > 10 or not body.isdigit():
        return None
    value = int(text)
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value


def split_pairs(tokens, allowed):
    """Validate key=value shape and return raw string values."""
    result = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "SYNTAX"
        key, raw = token.split("=", 1)
        key = key.lower()
        if not key or not raw or not key.isalpha():
            return None, "SYNTAX"
        if key not in allowed:
            return None, "ARG"
        if key in result:
            return None, "SYNTAX"
        result[key] = raw
    return result, None


def decode_args(tokens, allowed):
    """Decode numeric key=value pairs into a dictionary."""
    pairs, error = split_pairs(tokens, allowed)
    if error:
        return None, error
    result = {}
    for key, raw in pairs.items():
        number = decode_int(raw)
        if number is None:
            return None, "ARG"
        result[key] = number
    return result, None


def in_range(value, low, high):
    """Return whether an integer lies in an inclusive range."""
    return low <= value <= high
