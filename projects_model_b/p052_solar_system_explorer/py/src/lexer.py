"""Tokenizer and typed option decoders for the line protocol."""


class ParseError(Exception):
    """Carries the stable ERR code emitted by the CLI."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a line into an upper command and lower-case key/value options."""
    words = line.strip().split()
    if not words:
        return "", {}
    command = words[0].upper()
    options = {}
    for word in words[1:]:
        if word.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = word.split("=")
        key = key.lower()
        if not key or not value or key in options:
            raise ParseError("SYNTAX")
        options[key] = value
    return command, options


def allow_only(options, allowed):
    """Reject any option outside a command's declared schema."""
    for key in options:
        if key not in allowed:
            raise ParseError("SYNTAX")


def int_arg(options, key, low, high, default=None):
    """Decode a bounded decimal integer argument."""
    if key not in options:
        if default is not None:
            return default
        raise ParseError("ARG")
    try:
        value = int(options[key])
    except ValueError:
        raise ParseError("ARG")
    if value < low or value > high:
        raise ParseError("ARG")
    return value


def text_arg(options, key, allowed=None, maximum=12):
    """Decode a non-empty identifier or canonical world token."""
    value = options.get(key)
    if value is None or len(value) > maximum:
        raise ParseError("ARG")
    if allowed is not None and value not in allowed:
        raise ParseError("ARG")
    return value


def mission_id(options):
    """Decode an ASCII-only mission identifier."""
    value = text_arg(options, "id", maximum=8)
    if any(char not in "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" for char in value):
        raise ParseError("ARG")
    return value
