"""Line tokenization and strict integer decoding for the block matcher."""
import re

_INT_PATTERN = re.compile(r"-?[0-9]+\Z")


class CliError(Exception):
    """Protocol failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one non-empty input line on whitespace."""
    return line.strip().split()


def decode_fields(tokens):
    """Decode key=value tokens into a duplicate-free mapping."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise CliError("ERR ARGS")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise CliError("ERR ARGS")
        fields[key] = value
    return fields


def decode_int(text, low, high):
    """Validate a decimal integer against an inclusive range."""
    if _INT_PATTERN.fullmatch(text) is None:
        raise CliError("ERR ARGS")
    try:
        value = int(text, 10)
    except ValueError:
        raise CliError("ERR ARGS")
    if value < low or value > high:
        raise CliError("ERR RANGE")
    return value


def require_fields(fields, names):
    """Require exactly the named fields and return them in call order."""
    if set(fields.keys()) != set(names):
        raise CliError("ERR ARGS")
    return [fields[name] for name in names]


def require_no_fields(tokens):
    """Reject trailing tokens for commands that take no arguments."""
    if len(tokens) > 1:
        raise CliError("ERR ARGS")
