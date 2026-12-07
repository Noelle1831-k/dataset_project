"""Line tokenization and strict primitive decoding."""


def tokenize(line):
    """Split one protocol line on ASCII whitespace."""
    return line.split()


def is_digits(text):
    """True when every character is an ASCII decimal digit."""
    if not text:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text, low, high):
    """Decode a bounded base-10 integer, returning (value, error)."""
    if not text:
        return None, "ARG"
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if not is_digits(body):
        return None, "ARG"
    value = sign * int(body)
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def parse_pairs(tokens, allowed):
    """Decode unique key=value tokens against an allowed-key set."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value:
            return None, "ARG"
        if key not in allowed or key in pairs:
            return None, "ARG"
        pairs[key] = value
    return pairs, None


def parse_enum(text, choices):
    """Return a canonical lowercase enum member or an ARG error."""
    value = text.lower()
    if value not in choices:
        return None, "ARG"
    return value, None
