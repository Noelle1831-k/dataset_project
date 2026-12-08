"""Line tokenizer and strict typed decoders for the tycoon protocol."""

MAX_ID_LEN = 24
_ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class LexError(Exception):
    """Protocol failure carrying a stable public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(raw):
    """Strip a stdin line and return (command, field tokens), or None."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def decode_fields(tokens):
    """Decode key=value tokens, rejecting malformed and duplicate keys."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("ARG")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("ARG")
        fields[key] = value
    return fields


def require_fields(fields, required, optional=()):
    """Enforce the exact field vocabulary for one command."""
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")
    for key in required:
        if key not in fields:
            raise LexError("ARG")


def parse_int(text, low, high):
    """Parse an optionally negative decimal integer inside an inclusive range."""
    digits = text[1:] if text.startswith("-") else text
    if not digits or not all(ch >= "0" and ch <= "9" for ch in digits):
        raise LexError("TYPE")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_id(text):
    """Validate and return a compact identifier token."""
    if not 1 <= len(text) <= MAX_ID_LEN:
        raise LexError("ARG")
    if any(ch not in _ID_CHARS for ch in text):
        raise LexError("ARG")
    return text


def parse_choice(text, choices):
    """Normalize a case-insensitive enum token against a fixed vocabulary."""
    value = text.upper()
    if value not in choices:
        raise LexError("ARG")
    return value
