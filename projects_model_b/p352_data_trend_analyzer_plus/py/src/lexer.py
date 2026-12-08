"""Line tokenizer and strict scalar decoders for the trend CLI."""

from domain import VALUE_MIN, VALUE_MAX, HORIZON_MAX, TOP_MAX


class LexError(Exception):
    """A protocol error carrying a stable public code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Split a non-blank line into an upper-case command and key/value map."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX")
        key = key.lower()
        if key in args:
            raise LexError("ARG")
        args[key] = value
    return command, args


def require(args, allowed, required):
    """Enforce an exact key vocabulary and required-key set."""
    keys = set(args)
    if not set(required).issubset(keys) or not keys.issubset(set(allowed)):
        raise LexError("ARG")


def parse_int(text, low, high):
    """Decode a base-ten signed integer and enforce inclusive bounds."""
    if not text:
        raise LexError("ARG")
    body = text[1:] if text[0] in "+-" else text
    if not body or any(ch < "0" or ch > "9" for ch in body):
        raise LexError("ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_value(text):
    return parse_int(text, VALUE_MIN, VALUE_MAX)


def parse_horizon(text):
    return parse_int(text, 1, HORIZON_MAX)


def parse_top(text):
    return parse_int(text, 1, TOP_MAX)


def parse_steps(text):
    return parse_int(text, 1, 4096)
