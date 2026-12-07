"""Small line lexer and strict scalar decoders for the puzzle protocol."""

MAX_LINE = 1024
MAX_TOKENS = 9


class LexError(Exception):
    """Raised with a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(text):
    """Return (lowercase command, key/value dict) or raise LexError."""
    if len(text) > MAX_LINE:
        raise LexError("SYNTAX")
    parts = text.strip().split()
    if not parts:
        return None
    if len(parts) > MAX_TOKENS:
        raise LexError("SYNTAX")
    command = parts[0]
    if "=" in command or not command.isalpha():
        raise LexError("SYNTAX")
    params = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value or "=" in value or not key.isalpha():
            raise LexError("SYNTAX")
        key = key.lower()
        if key in params:
            raise LexError("SYNTAX")
        params[key] = value
    return command.lower(), params


def decode_int(text, low, high):
    """Decode an optionally signed decimal integer and enforce bounds."""
    if not text:
        raise LexError("SYNTAX")
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        raise LexError("SYNTAX")
    if len(body) > 18:
        raise LexError("BOUNDS")
    value = int(text, 10)
    if value < low or value > high:
        raise LexError("BOUNDS")
    return value


def require_params(params, allowed, required):
    """Validate the parameter vocabulary and required-key set."""
    for key in params:
        if key not in allowed:
            raise LexError("ARG")
    for key in required:
        if key not in params:
            raise LexError("ARG")


def text_param(params, key, choices, default=None):
    """Normalize a lowercase enumerated token."""
    raw = params.get(key, default)
    if raw is None:
        raise LexError("ARG")
    value = raw.lower()
    if value not in choices:
        raise LexError("ARG")
    return value


def optional_int(params, key, low, high, default):
    """Decode an optional bounded integer parameter."""
    if key not in params:
        return default
    return decode_int(params[key], low, high)
