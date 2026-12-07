"""Line tokenizer and strict integer parsing helpers."""

MAX_TOKEN_LEN = 32


def tokenize(line):
    """Split a protocol line on runs of whitespace."""
    tokens = []
    for raw in line.split():
        tokens.append(raw)
    return tokens


def parse_int(token):
    """Parse a strict integer: optional '-', then one or more digits."""
    if token is None:
        return None
    if len(token) == 0 or len(token) > MAX_TOKEN_LEN:
        return None
    start = 0
    if token[0] == "-":
        start = 1
    if start >= len(token):
        return None
    for i in range(start, len(token)):
        ch = token[i]
        if ch < "0" or ch > "9":
            return None
    return int(token)


def parse_args(tokens, count):
    """Return count parsed integers, or None if arity/type is invalid."""
    if len(tokens) - 1 != count:
        return None

    values = []
    for i in range(1, count + 1):
        value = parse_int(tokens[i])
        if value is None:
            return None
        values.append(value)
    return values


def in_range(value, low, high):
    """Inclusive integer domain check."""
    return value >= low and value <= high


def err(code):
    """Format one protocol error reply."""
    return ["ERR " + code]
