"""Line tokenization and strict numeric decoding for the conquest CLI."""


class LexError(Exception):
    """Raised when a line cannot be decoded syntactically."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(raw):
    """Split a non-blank line into whitespace-delimited tokens."""
    return raw.strip().split()


def require_arity(args, count):
    """Enforce an exact argument count after the command token."""
    if len(args) != count:
        raise LexError("SYNTAX")


def require_range_arity(args, low, high):
    """Enforce an inclusive argument-count range."""
    if len(args) < low or len(args) > high:
        raise LexError("SYNTAX")


def command_of(tokens):
    """Return the upper-case command word."""
    if not tokens:
        raise LexError("SYNTAX")
    return tokens[0].upper()


def decode_int(token):
    """Decode a base-10 integer token without accepting junk."""
    body = token[1:] if token.startswith("-") else token
    if not body or len(body) > 9 or not body.isdigit():
        raise LexError("SYNTAX")
    value = int(token)
    return value


def bounded_int(token, low, high):
    """Decode an integer and check inclusive domain bounds."""
    value = decode_int(token)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def split_pair(token):
    """Split one key=value predicate token."""
    if "=" not in token:
        raise LexError("SYNTAX")
    key, value = token.split("=", 1)
    if not key or not value:
        raise LexError("SYNTAX")
    return key.lower(), value
