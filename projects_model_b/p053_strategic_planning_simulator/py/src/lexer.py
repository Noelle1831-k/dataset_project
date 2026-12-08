"""Line tokenizer and strict typed-value decoders for the simulator."""


class LexError(Exception):
    """A protocol failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(raw):
    """Split a non-blank input line into whitespace-delimited tokens."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > 9:
        raise LexError("SYNTAX")
    return parts


def decode_int(text, low=None, high=None):
    """Decode a signed decimal integer and enforce optional inclusive bounds."""
    if not text or len(text) > 12:
        raise LexError("ARG")
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(text)
    if low is not None and value < low:
        raise LexError("RANGE")
    if high is not None and value > high:
        raise LexError("RANGE")
    return value


def parse_args(parts, allowed):
    """Parse `key=value` tokens, rejecting duplicates and unknown keys."""
    args = {}
    for token in parts:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key != key.lower() or key not in allowed:
            raise LexError("ARG")
        if key in args:
            raise LexError("ARG")
        args[key] = value
    return args


def parse_line(raw):
    """Return `(COMMAND, argument_tokens)` or None for a blank line."""
    parts = tokenize(raw)
    if parts is None:
        return None
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    return command, parts[1:]
