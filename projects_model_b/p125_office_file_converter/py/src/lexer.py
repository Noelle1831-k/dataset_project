"""Line tokenizer plus strict primitive decoders."""


def tokenize(line):
    return line.strip().split()


def decode_int(token, low, high):
    """Decode a bounded non-negative decimal integer or return None."""
    if token is None or not token.isdigit():
        return None
    if len(token) > 1 and token[0] == "0":
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def decode_id(token):
    """Accept compact alphanumeric ids with underscore or dash."""
    if token is None or not (1 <= len(token) <= 24):
        return None
    for ch in token:
        if not (ch.isalnum() or ch in "_-"):
            return None
    return token


def decode_word(token, allowed):
    """Decode one member of a lowercase vocabulary."""
    if token is None:
        return None
    value = token.lower()
    return value if value in allowed else None


def parse_cmd(line):
    """Return (uppercase command, argument tokens) or (None, None)."""
    tokens = tokenize(line)
    if not tokens:
        return None, None
    return tokens[0].upper(), tokens[1:]


def split_assignment(token):
    """Split a single key=value token; reject extra equals signs."""
    if token.count("=") != 1:
        return None, None
    key, value = token.split("=")
    if not key or not value:
        return None, None
    return key.lower(), value
