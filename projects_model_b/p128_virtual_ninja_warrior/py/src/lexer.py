"""Token and scalar validation for the ninja CLI protocol."""


class LexError(Exception):
    """Carries a stable error code to the command router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(token, low, high):
    """Parse a canonical base-10 integer and enforce inclusive bounds."""
    body = token[1:] if token.startswith("-") else token
    if not body or not body.isdigit():
        raise LexError("NUMBER")
    value = int(token, 10)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_ident(token, maximum):
    """Validate an identifier/name containing only alphanumerics, dash, underscore."""
    if not token or len(token) > maximum:
        raise LexError("ID")
    for char in token:
        if not (char.isalnum() or char in "_-"):
            raise LexError("NAME" if maximum > 16 else "ID")
    return token


def parse_status(token):
    """Decode a query status filter."""
    value = token.upper()
    if value not in ("ANY", "ACTIVE", "DOWN"):
        raise LexError("STATUS")
    return value
