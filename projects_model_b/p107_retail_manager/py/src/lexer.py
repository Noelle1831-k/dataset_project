"""Line tokenizer and typed argument decoders for the retail CLI."""


class LexError(Exception):
    """A syntax or argument error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Command:
    """A parsed command name plus normalized keyword arguments."""

    def __init__(self, name, args):
        self.name = name
        self.args = args


def tokenize(line):
    """Split a non-empty input line on ASCII whitespace."""
    return line.strip().split()


def parse_line(line):
    """Parse one line into a Command, rejecting malformed tokens."""
    parts = tokenize(line)
    if not parts:
        raise LexError("SYNTAX")
    name = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            raise LexError("ARG")
        args[key] = value
    return Command(name, args)


def decode_int(args, key, low, high):
    """Decode one required integer argument inside an inclusive range."""
    if key not in args:
        raise LexError("ARG")
    raw = args[key]
    try:
        value = int(raw, 10)
    except (TypeError, ValueError):
        raise LexError("ARG")
    if value < low or value > high:
        raise LexError("ARG")
    return value


def decode_optional_int(args, key, default, low, high):
    """Decode an optional integer, falling back to a known-good default."""
    if key not in args:
        return default
    return decode_int(args, key, low, high)


def validate_keys(args, required, optional):
    """Require all keys and reject every keyword outside the schema."""
    for key in required:
        if key not in args:
            raise LexError("ARG")
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            raise LexError("ARG")


def decode_choice(args, key, choices, default):
    """Decode a lowercase token choice with an optional default."""
    value = args.get(key, default).lower()
    if value not in choices:
        raise LexError("ARG")
    return value
