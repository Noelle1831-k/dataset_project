"""Token and scalar decoding for the line protocol."""

EXIT_WORDS = ("EXIT", "QUIT")
TOKEN_KEYS = ("id", "name", "sport", "level", "target", "reps", "score", "steps", "min", "sort", "k")


def tokenize(line):
    """Split a non-empty protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def split_kv(tokens):
    """Decode distinct key=value tokens, returning None on malformed input."""
    out = {}
    for token in tokens:
        if token.count("=") != 1:
            return None
        key, value = token.split("=")
        if not key or not value or key in out:
            return None
        out[key] = value
    return out


def parse_int(text):
    """Parse an optionally negative base-10 integer without library coercion."""
    if not text:
        return None
    sign = 1
    start = 0
    if text[0] == "-":
        sign = -1
        start = 1
    if start == len(text):
        return None
    for char in text[start:]:
        if char < "0" or char > "9":
            return None
    return sign * int(text[start:])


def bounded_int(text, low, high):
    """Return a bounded integer or None when the token is invalid."""
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_atom(text):
    """Accept compact sports identifiers without whitespace."""
    if not text or len(text) > 40:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def decode_command(line):
    """Return (uppercase command, argument tokens) for a protocol line."""
    tokens = tokenize(line)
    if not tokens:
        return "", []
    return tokens[0].upper(), tokens[1:]
