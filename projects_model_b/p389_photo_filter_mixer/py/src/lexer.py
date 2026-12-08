"""Strict line tokenizer and scalar decoders."""

MAX_ID_LEN = 16
MAX_INT_DIGITS = 12
CATEGORIES = ("WARM", "COOL", "MONO", "VIVID")


class Decoded:
    """Small value/status pair used by command parsers."""

    def __init__(self, ok, value=0):
        self.ok = ok
        self.value = value


def clean_line(raw):
    """Return a trimmed command line, or None for a blank/comment line."""
    if raw is None:
        return None
    text = raw.strip()
    if not text or text.startswith("#"):
        return None
    return text


def tokenize(text):
    """Split a cleaned line on arbitrary ASCII whitespace."""
    return text.split()


def decode_int(token):
    """Decode a strict signed decimal integer without Python-only syntax."""
    if token is None or not token:
        return Decoded(False)
    body = token
    if body[0] in ("+", "-"):
        body = body[1:]
    if not body or len(body) > MAX_INT_DIGITS:
        return Decoded(False)
    for ch in body:
        if ch < "0" or ch > "9":
            return Decoded(False)
    try:
        value = int(token, 10)
    except ValueError:
        return Decoded(False)
    return Decoded(True, value)


def valid_id(token):
    """Check the stable identifier alphabet and length."""
    if token is None or len(token) < 1 or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def valid_category(token):
    """Return whether a token is a supported filter family."""
    return token in CATEGORIES


def expect_count(tokens, count):
    """Check exact arity without silently accepting extra fields."""
    return len(tokens) == count


def decode_range(token, low, high):
    """Decode an integer and enforce an inclusive numeric range."""
    decoded = decode_int(token)
    if not decoded.ok or decoded.value < low or decoded.value > high:
        return Decoded(False)
    return decoded
