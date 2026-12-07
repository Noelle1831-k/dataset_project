"""Line tokenizer and strict primitive decoders for the betting CLI."""
MAX_TEXT = 16
LOWER = "abcdefghijklmnopqrstuvwxyz"
DIGITS = "0123456789"
TEXT_CHARS = LOWER + DIGITS + "_-"


class TokenError(Exception):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code):
        self.code = code
        super().__init__(code)


def _valid_key(key):
    if not key or key[0] not in LOWER:
        return False
    return all(ch in TEXT_CHARS for ch in key)


def tokenize(line):
    """Return (uppercase command, token dict) or raise TokenError."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    tokens = {}
    for raw in parts[1:]:
        if "=" not in raw:
            raise TokenError("SYNTAX")
        key, value = raw.split("=", 1)
        if not _valid_key(key) or not value:
            raise TokenError("BAD_ARG")
        if key in tokens:
            raise TokenError("DUPLICATE")
        if len(value) > MAX_TEXT:
            raise TokenError("BOUNDS")
        tokens[key] = value
    return command, tokens


def parse_int(value, low, high):
    """Parse an unsigned base-10 integer inside inclusive bounds."""
    if not value or any(ch not in DIGITS for ch in value):
        raise TokenError("BAD_ARG")
    number = int(value)
    if number < low or number > high:
        raise TokenError("BOUNDS")
    return number


def parse_text(value):
    """Validate and return a short identifier or display name."""
    if len(value) < 1 or len(value) > MAX_TEXT:
        raise TokenError("BOUNDS")
    if any(ch not in TEXT_CHARS for ch in value):
        raise TokenError("BAD_ARG")
    return value


def parse_choice(value, choices):
    """Match one of a fixed set of lowercase field values."""
    if value not in choices:
        raise TokenError("BAD_ARG")
    return value
