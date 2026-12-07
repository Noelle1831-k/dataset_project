"""Line tokenizer and strict scalar decoders for the highlight engine."""

MAX_ABS = 1_000_000_000


def tokenize(line):
    """Return whitespace-separated tokens, or an empty list for a blank line."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    """Decode a bounded decimal integer without accepting signs such as '+'."""
    if not token:
        return None, "ERR TYPE"
    sign = 1
    digits = token
    if token[0] == "-":
        sign = -1
        digits = token[1:]
    if not digits or not digits.isascii() or not digits.isdigit():
        return None, "ERR TYPE"
    value = sign * int(digits)
    if value < -MAX_ABS or value > MAX_ABS:
        return None, "ERR RANGE"
    return value, None


def valid_id(token):
    """Validate the compact identifier alphabet used by videos and segments."""
    if token is None or not 1 <= len(token) <= 16:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-")):
            return False
    return True


def exact_arity(tokens, expected):
    """Check an exact argument count, including the command token."""
    return len(tokens) == expected


def arity_between(tokens, low, high):
    """Check an inclusive argument count for commands with optional fields."""
    return low <= len(tokens) <= high


def decode_required(tokens):
    """Decode all supplied tokens into integers, stopping on first error."""
    values = []
    for token in tokens:
        value, error = parse_int(token)
        if error is not None:
            return None, error
        values.append(value)
    return values, None
