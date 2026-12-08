"""Line tokenizer and typed decoders for the War Front CLI."""

MAX_UNITS = 4096
MAX_ID = 8
KINDS = ("INFANTRY", "ARMOR", "ARTILLERY", "RECON")


class LexError(Exception):
    """Raised when a token fails syntax or bounds validation."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line on ASCII whitespace."""
    return line.split()


def decode_uint(token, low, high):
    """Decode a strict non-negative decimal integer within [low, high]."""
    if not token or not token.isdigit():
        raise LexError("BAD_NUMBER")
    if len(token) > 6:
        raise LexError("BAD_NUMBER")
    value = int(token)
    if value < low or value > high:
        raise LexError("BAD_NUMBER")
    return value


def decode_id(token):
    """Decode a unit identifier (1..8 uppercase alphanumerics or '-')."""
    if not token or len(token) > MAX_ID:
        raise LexError("BAD_ID")
    for ch in token:
        if not ("A" <= ch <= "Z" or "0" <= ch <= "9" or ch == "-"):
            raise LexError("BAD_ID")
    if token == "-":
        raise LexError("BAD_ID")
    return token


def decode_front(token):
    """Decode a front name (1..6 uppercase alphanumerics)."""
    if not token or len(token) > 6:
        raise LexError("BAD_FRONT")
    for ch in token:
        if not ("A" <= ch <= "Z" or "0" <= ch <= "9"):
            raise LexError("BAD_FRONT")
    return token


def decode_kind(token):
    """Decode an army kind token against the fixed kind table."""
    if token not in KINDS:
        raise LexError("BAD_KIND")
    return token


def decode_pairs(tokens):
    """Decode whitespace separated key=value filter arguments."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("BAD_FILTER")
        key, _, value = token.partition("=")
        if not key or not value or key in pairs:
            raise LexError("BAD_FILTER")
        pairs[key] = value
    return pairs
