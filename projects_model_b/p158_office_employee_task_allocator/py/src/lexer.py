"""Line tokenizer and typed field decoders for the allocator protocol."""


class CliError(Exception):
    """Protocol failure carrying one stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


IDENT_CHARS = frozenset(
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
)


def tokenize(line):
    """Split one raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_fields(tokens):
    """Decode key=value tokens into a flat field dictionary."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise CliError("SYNTAX")
        key, _, value = token.partition("=")
        if not key or key in fields:
            raise CliError("SYNTAX")
        fields[key] = value
    return fields


def check_keys(fields, allowed):
    """Reject keys that the current command does not understand."""
    for key in fields:
        if key not in allowed:
            raise CliError("SYNTAX")


def int_field(fields, key, low, high, default=None):
    """Decode a bounded integer field, honouring an optional default."""
    if key not in fields:
        if default is None:
            raise CliError("MISSING_ARG")
        return default
    text = fields[key]
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit():
        raise CliError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise CliError("RANGE")
    return value


def str_field(fields, key, max_len=24, default=None):
    """Decode a short identifier/title token with an explicit default."""
    if key not in fields:
        if default is None:
            raise CliError("MISSING_ARG")
        return default
    value = fields[key]
    if not value or len(value) > max_len:
        raise CliError("BAD_ARG")
    for char in value:
        if char not in IDENT_CHARS:
            raise CliError("BAD_ARG")
    return value


def enum_field(fields, key, choices, default=None):
    """Decode an upper-case enum token, accepting lower-case input."""
    if key not in fields:
        if default is None:
            raise CliError("MISSING_ARG")
        return default
    value = fields[key].upper()
    if value not in choices:
        raise CliError("BAD_ARG")
    return value
