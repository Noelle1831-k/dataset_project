"""Tokenizer and typed decoder for the note-trainer line protocol."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
DIGITS = "0123456789"
MAX_ID_LEN = 12


class LexError(Exception):
    """Carries an ERR code that the router prints verbatim."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a line into whitespace tokens, keeping empty input empty."""
    return line.split()


def split_kv(raw):
    """Split a `key=value` token, rejecting malformed shapes."""
    if "=" not in raw:
        raise LexError("SYNTAX")
    key, value = raw.split("=", 1)
    if not key or not value:
        raise LexError("SYNTAX")
    return key.lower(), value


def parse_args(tokens, required, optional=()):
    """Decode argument tokens into a dict, enforcing the allowed key set."""
    allowed = list(required) + list(optional)
    out = {}
    for raw in tokens:
        key, value = split_kv(raw)
        if key not in allowed or key in out:
            raise LexError("SYNTAX")
        out[key] = value
    for key in required:
        if key not in out:
            raise LexError("SYNTAX")
    return out


def decode_int(raw, low, high):
    """Strict base-10 decode with an explicit sign and inclusive bounds."""
    body = raw
    sign = 1
    if body[:1] == "-":
        sign = -1
        body = body[1:]
    if not body:
        raise LexError("ARG")
    for ch in body:
        if ch not in DIGITS:
            raise LexError("ARG")
    value = sign * int(body)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def decode_id(raw):
    """Validate an entity id: short, ASCII, no whitespace or punctuation."""
    if len(raw) < 1 or len(raw) > MAX_ID_LEN:
        raise LexError("ARG")
    for ch in raw:
        if ch not in ID_CHARS:
            raise LexError("ARG")
    return raw
