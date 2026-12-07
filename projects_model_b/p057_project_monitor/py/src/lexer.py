"""Token decoding and syntax validation for the monitor protocol."""


class CliError(Exception):
    """Expected command failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize_line(line):
    """Split a raw stdin line into whitespace-delimited tokens."""
    return line.strip().split()


def decode_int(token, low, high):
    """Decode one exact decimal integer inside an inclusive range."""
    text = token
    body = text[1:] if text[:1] in ("+", "-") else text
    if not body or not body.isdigit():
        raise CliError("INT")
    try:
        value = int(text, 10)
    except ValueError:
        raise CliError("INT")
    if value < low or value > high:
        raise CliError("RANGE")
    return value


def decode_id(token):
    """Validate an entity id without rewriting its case."""
    if not token or len(token) > 24:
        raise CliError("ID")
    for char in token:
        if not (char.isalnum() or char in ("_", "-")):
            raise CliError("ID")
    return token


def decode_pairs(tokens, allowed):
    """Decode key=value clauses and reject duplicates or unknown keys."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise CliError("SYNTAX")
        key, value = token.split("=", 1)
        if key not in allowed or key in pairs:
            raise CliError("FILTER_ARG")
        pairs[key] = value
    return pairs


def decode_enum(token, choices):
    """Require one canonical lowercase choice token."""
    value = token.lower()
    if value not in choices:
        raise CliError("VALUE")
    return value
