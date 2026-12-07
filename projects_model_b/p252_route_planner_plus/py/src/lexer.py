"""Line tokenization, field decoding and strict scalar validation."""


class CliError(Exception):
    """A recoverable protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-empty protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_uint(raw, low, high):
    """Parse an ASCII decimal integer strictly inside [low, high]."""
    if raw is None or not raw or any(ch not in "0123456789" for ch in raw):
        raise CliError("BAD_ARGS")
    value = int(raw)
    if value < low or value > high:
        raise CliError("BAD_ARGS")
    return value


def parse_identifier(raw):
    """Validate and return a stable route identifier."""
    if raw is None or not 1 <= len(raw) <= 16:
        raise CliError("BAD_ARGS")
    if any(ch not in "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_" for ch in raw):
        raise CliError("BAD_ARGS")
    return raw


def partition(tokens):
    """Separate bare positional tokens from key=value fields."""
    positionals = []
    fields = {}
    for token in tokens:
        if "=" in token:
            pieces = token.split("=")
            if len(pieces) != 2 or not pieces[0] or not pieces[1]:
                raise CliError("SYNTAX")
            key, value = pieces
            if key in fields:
                raise CliError("SYNTAX")
            fields[key] = value
        else:
            if fields:
                raise CliError("SYNTAX")
            positionals.append(token)
    return positionals, fields


def require_fields(fields, required):
    """Reject missing or unknown field names."""
    allowed = set(required)
    if any(key not in allowed for key in fields):
        raise CliError("BAD_ARGS")
    if any(key not in fields for key in required):
        raise CliError("SYNTAX")
