"""Strict whitespace tokenizer and scalar decoders for the shootout protocol."""


class LexError(Exception):
    """Raised when a line violates the key=value grammar."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a physical line into command and argument tokens."""
    return line.strip().split()


def parse_key_values(tokens):
    """Decode one or more key=value tokens into a dictionary."""
    args = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return args


def parse_int(text, low=None, high=None):
    """Parse a base-10 integer and enforce inclusive bounds."""
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(text)
    if low is not None and value < low:
        raise LexError("RANGE")
    if high is not None and value > high:
        raise LexError("RANGE")
    return value


def require_keys(args, required, optional=()):
    """Validate that all required keys exist and no unknown keys appear."""
    if any(key not in args for key in required):
        raise LexError("ARG")
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in args):
        raise LexError("ARG")


def command_and_args(line):
    """Return a command plus decoded arguments, or None for ignored lines."""
    tokens = tokenize(line)
    if not tokens or tokens[0].startswith("#"):
        return None
    return tokens[0].upper(), parse_key_values(tokens[1:])
