"""Line tokenization and strict scalar decoders for BreachAlert."""


def tokenize(line):
    """Split a protocol line on arbitrary ASCII whitespace."""
    return line.split()


def parse_int(text):
    """Decode a signed base-10 integer, or return None for malformed input."""
    if not text:
        return None
    index = 0
    sign = 1
    if text[0] in "+-":
        sign = -1 if text[0] == "-" else 1
        index = 1
    if index >= len(text):
        return None
    value = 0
    while index < len(text):
        char = text[index]
        if not ("0" <= char <= "9"):
            return None
        value = value * 10 + (ord(char) - 48)
        index += 1
    return sign * value


def is_alnum_token(text, maximum):
    """Return true when a token is non-empty, bounded, and alphanumeric."""
    if text is None or len(text) < 1 or len(text) > maximum:
        return False
    for char in text:
        if not (char.isascii() and char.isalnum()):
            return False
    return True


def parse_assignment(token):
    """Split one key=value assignment into a pair, rejecting extra equals."""
    if "=" not in token:
        return None
    key, value = token.split("=", 1)
    if not key or not value:
        return None
    return (key, value)


def parse_filter(token):
    """Parse key=value or key<op>value into (key, operator, value)."""
    for operator in (">=", "<=", ">", "<", "="):
        marker = operator
        position = token.find(marker)
        if position > 0:
            key = token[:position]
            value = token[position + len(marker):]
            if not key or not value:
                return None
            return (key, operator, value)
    return None
