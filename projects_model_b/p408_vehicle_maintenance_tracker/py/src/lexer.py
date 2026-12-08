"""Line tokenizer and strict scalar decoders for the tracker protocol."""


class LexError(Exception):
    """Protocol error carrying a stable machine-readable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Split a line into an uppercase verb and unique key=value arguments."""
    parts = line.split()
    if not parts:
        return None
    command = parts[0]
    if not command.isalpha() or command != command.upper():
        raise LexError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not value:
            raise LexError("SYNTAX")
        if not key or key != key.lower() or not all(
            char.isalnum() or char == "_" for char in key
        ):
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args


def decode_int(raw, low, high):
    """Decode a canonical signed integer and enforce inclusive bounds."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        raise LexError("VALUE")
    value = int(raw)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def decode_text(raw, low, high):
    """Decode a compact alphanumeric identifier-like token."""
    if len(raw) < low or len(raw) > high:
        raise LexError("VALUE")
    for char in raw:
        if not (char.isalnum() or char in "_-"):
            raise LexError("VALUE")
    return raw


def require_keys(args, names):
    """Require exactly the listed argument names, in a stable check order."""
    if set(args) != set(names):
        raise LexError("ARG")
    for name in names:
        if name not in args:
            raise LexError("ARG")
    return [args[name] for name in names]


def allow_keys(args, names):
    """Reject any argument outside the command's accepted option set."""
    for name in args:
        if name not in names:
            raise LexError("ARG")


def optional_int(args, name, low, high, default):
    """Decode an optional integer option or return its default."""
    if name not in args:
        return default
    return decode_int(args[name], low, high)


def optional_text(args, name, low, high, default):
    """Decode an optional text option or return its default."""
    if name not in args:
        return default
    return decode_text(args[name], low, high)
