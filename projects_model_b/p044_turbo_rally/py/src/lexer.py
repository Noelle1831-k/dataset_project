"""Line tokenizer and strict typed argument decoders."""


class LexError(Exception):
    """A recoverable protocol or value error with a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Return (upper-case command, raw key/value tokens) for a non-blank line."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    return parts[0].upper(), parts[1:]


def decode_pairs(tokens):
    """Decode whitespace tokens into a lowercase-key parameter dictionary."""
    params = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in params:
            raise LexError("SYNTAX")
        if not key.replace("_", "a").isalnum():
            raise LexError("BAD_KEY")
        params[key] = value
    return params


def decode_int(text, low, high):
    """Parse a strictly bounded base-10 integer without relying on int()."""
    if not text:
        raise LexError("BAD_VALUE")
    pos = 0
    sign = 1
    if text[0] in "+-":
        sign = -1 if text[0] == "-" else 1
        pos = 1
    if pos >= len(text):
        raise LexError("BAD_VALUE")
    total = 0
    for ch in text[pos:]:
        if ch < "0" or ch > "9":
            raise LexError("BAD_VALUE")
        total = total * 10 + (ord(ch) - 48)
        if total > high + 1:
            raise LexError("BAD_VALUE")
    total *= sign
    if total < low or total > high:
        raise LexError("BAD_VALUE")
    return total


def decode_id(text):
    """Validate a compact ASCII entity identifier."""
    if not text or len(text) > 12:
        raise LexError("BAD_VALUE")
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "-_.")):
            raise LexError("BAD_VALUE")
    return text


def decode_name(text):
    """Validate a display name that never needs quoting in the protocol."""
    if not text or len(text) > 24:
        raise LexError("BAD_VALUE")
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "-_.")):
            raise LexError("BAD_VALUE")
    return text


def require(params, key):
    """Fetch a required parameter or raise the protocol's missing-id code."""
    if key not in params:
        raise LexError("MISSING_ID")
    return params[key]
