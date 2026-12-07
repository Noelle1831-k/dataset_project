"""Line tokenizer and strict scalar decoders for the revenue CLI."""
import re


class LexError(Exception):
    """Carries a stable public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Return the command and one value per key=value token."""
    parts = line.split()
    if not parts:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    if not re.fullmatch(r"[A-Z_]+", command):
        raise LexError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not key or not value or key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args


def check_args(args, allowed, required=()):
    """Validate the exact argument vocabulary and required keys."""
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
    for key in required:
        if key not in args:
            raise LexError("ARG")


def decode_int(text, low, high):
    """Decode a base-10 integer with inclusive bounds, no floats."""
    if not re.fullmatch(r"-[0-9]+|[0-9]+", text):
        raise LexError("ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value
