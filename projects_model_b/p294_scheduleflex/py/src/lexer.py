"""Line tokenizer and primitive value decoders for ScheduleFlex."""

import re

ID_PATTERN = re.compile(r"^[a-z][a-z0-9_]{0,15}$")
NUM_PATTERN = re.compile(r"^-?[0-9]{1,9}$")
KEY_PATTERN = re.compile(r"^[a-z][a-z0-9_]*$")


class LexError(Exception):
    """A tokenization or primitive decoding failure with a protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Split one protocol line into an upper-case command and argument map."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0]
    if not command.isalpha():
        raise LexError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not KEY_PATTERN.match(key) or not value:
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command.upper(), args


def parse_int(text):
    """Decode a bounded decimal integer, raising RANGE for oversized literals."""
    if not NUM_PATTERN.match(text):
        raise LexError("SYNTAX")
    value = int(text, 10)
    if value < -999999999 or value > 999999999:
        raise LexError("RANGE")
    return value


def parse_id(text):
    """Decode and syntax-check a task identifier."""
    if not ID_PATTERN.match(text):
        raise LexError("SYNTAX")
    return text


def require_keys(args, required, optional=()):
    """Enforce an exact allowed key set and return without mutating args."""
    allowed = set(required) | set(optional)
    if set(args.keys()) - allowed:
        raise LexError("SYNTAX")
    if any(key not in args for key in required):
        raise LexError("SYNTAX")
    return args
