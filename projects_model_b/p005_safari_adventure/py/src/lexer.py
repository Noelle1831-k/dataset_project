"""Line tokenizer and strict scalar decoders for the safari command stream."""
import re

_DIGITS = re.compile(r"^[0-9]+$")


class InputError(ValueError):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ParsedLine:
    """A command word, key=value options, and optional bare tokens."""

    __slots__ = ("command", "args", "positionals")

    def __init__(self, command, args, positionals):
        self.command = command
        self.args = args
        self.positionals = positionals


def parse_line(raw):
    """Tokenize one line; return None for blank input."""
    tokens = raw.strip().split()
    if not tokens:
        return None
    command = tokens[0].upper()
    args = {}
    positionals = []
    for token in tokens[1:]:
        if "=" in token:
            key, value = token.split("=", 1)
            key = key.lower()
            if not key or not value or not key.isascii() or key in args:
                raise InputError("SYNTAX")
            args[key] = value
        else:
            positionals.append(token.upper())
    return ParsedLine(command, args, positionals)


def ensure_keys(args, allowed):
    """Reject options outside a command's documented vocabulary."""
    if any(key not in allowed for key in args):
        raise InputError("BAD_ARG")


def token_arg(args, key, required=True, default=""):
    """Read an uppercase symbolic argument."""
    if key not in args:
        if required:
            raise InputError("BAD_ARG")
        return default
    raw = args[key]
    if not raw:
        raise InputError("BAD_ARG")
    return raw.upper()


def int_arg(args, key, required=True, default=0, lo=0, hi=None):
    """Read a base-10 non-negative integer with inclusive bounds."""
    if key not in args:
        if required:
            raise InputError("BAD_ARG")
        return default
    raw = args[key]
    if not _DIGITS.fullmatch(raw):
        raise InputError("BAD_ARG")
    value = int(raw)
    if value < lo or (hi is not None and value > hi):
        raise InputError("BAD_ARG")
    return value
