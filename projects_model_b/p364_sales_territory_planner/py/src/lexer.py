"""Line tokenization, pair decoding, and scalar validation."""


class LexError(Exception):
    """Carry a protocol error code out of the lexer."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Split a trimmed protocol line on arbitrary whitespace."""
    return line.strip().split()


def valid_token(value, limit):
    """Accept a compact identifier made of letters, digits, underscore, dash."""
    if not value or len(value) > limit:
        return False
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def normalize_code(value):
    """Canonicalize IDs and taxonomy labels."""
    if not valid_token(value, 32):
        raise LexError("ARG")
    return value.upper()


def normalize_rep(value):
    """Canonicalize sales-representative names."""
    if not valid_token(value, 24):
        raise LexError("ARG")
    return value.lower()


def parse_int(value):
    """Parse decimal digits explicitly so language behavior cannot drift."""
    if not value:
        raise LexError("ARG")
    sign = 1
    body = value
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if not body:
        raise LexError("ARG")
    total = 0
    for ch in body:
        if ch < "0" or ch > "9":
            raise LexError("ARG")
        total = total * 10 + (ord(ch) - 48)
        if total > 10**12:
            raise LexError("RANGE")
    return sign * total


def parse_int_arg(raw, low, high):
    """Parse and bounds-check a numeric key value."""
    number = parse_int(raw)
    if number < low or number > high:
        raise LexError("RANGE")
    return number


def parse_pairs(tokens, allowed):
    """Decode key=value tokens, rejecting duplicate or unknown keys."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key not in allowed:
            raise LexError("SYNTAX")
        if key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs
