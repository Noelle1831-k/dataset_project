"""Line tokenizer and primitive decoders for the tracker protocol."""

MAX_TOKENS = 5


class LexError(Exception):
    """Carries a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def valid_id(text):
    """Return True for a short protocol identifier."""
    if not (1 <= len(text) <= 16):
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def decode_int(text):
    """Decode a base-10 signed integer without whitespace tricks."""
    if text is None or text == "":
        raise LexError("SYNTAX")
    start = 0
    if text[0] in "+-":
        start = 1
    if start == len(text) or not text[start:].isdigit():
        raise LexError("ARG")
    return int(text)


def parse_line(line):
    """Tokenize a command line into command and ordered key/value pairs."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    if not (1 <= len(parts) <= MAX_TOKENS):
        raise LexError("SYNTAX")
    command = parts[0].upper()
    params = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = part.split("=")
        key = key.lower()
        if not key or not value or key in params:
            raise LexError("SYNTAX")
        params[key] = value
    return command, params


def require_exact(params, keys):
    """Require one exact key set, otherwise syntax failure."""
    if set(params.keys()) != set(keys):
        raise LexError("SYNTAX")


def require_optional(params, required, optional):
    """Validate required keys plus an optional key subset."""
    allowed = set(required) | set(optional)
    if not set(required).issubset(params) or not set(params).issubset(allowed):
        raise LexError("SYNTAX")


def read_id(value):
    """Validate and return an identifier value."""
    if not valid_id(value):
        raise LexError("ID")
    return value


def read_bounded(value, low, high):
    """Decode an integer and enforce an inclusive range."""
    number = decode_int(value)
    if number < low or number > high:
        raise LexError("ARG")
    return number
