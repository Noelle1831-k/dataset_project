"""Line tokenizer, typed argument decoding and protocol-level validation."""

MAX_TOKEN_LEN = 96
MAX_INT_DIGITS = 12
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class ParseError(Exception):
    """Carries a stable ERR code plus an optional offending detail token."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def split_tokens(line):
    """Split a raw protocol line into an upper-case verb and key=value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, []
    if len(parts[0]) > MAX_TOKEN_LEN:
        raise ParseError("SYNTAX")
    tokens = []
    for part in parts[1:]:
        if part.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = part.split("=")
        if not key or not value or len(key) > MAX_TOKEN_LEN:
            raise ParseError("SYNTAX")
        tokens.append((key.lower(), value))
    return parts[0].upper(), tokens


def decode_args(tokens, required, optional=()):
    """Decode tokens into a dict, rejecting unknown and repeated keys."""
    allowed = set(required) | set(optional)
    args = {}
    for key, value in tokens:
        if key not in allowed:
            raise ParseError("ARG", key)
        if key in args:
            raise ParseError("SYNTAX")
        args[key] = value
    for key in required:
        if key not in args:
            raise ParseError("ARG", key)
    return args


def parse_int(text, lo, hi):
    """Strict base-10 decode with an inclusive numeric range check."""
    body = text[1:] if text[:1] in "+-" else text
    if not body or len(body) > MAX_INT_DIGITS or any(ch not in "0123456789" for ch in body):
        raise ParseError("ARG", text)
    value = int(text)
    if value < lo or value > hi:
        raise ParseError("RANGE", text)
    return value


def parse_id(text, hi=32):
    """Validate a clip identifier against the protocol alphabet."""
    if len(text) < 1 or len(text) > hi or any(ch not in ID_CHARS for ch in text):
        raise ParseError("ARG", text)
    return text


def normalize_key(text):
    """Canonical lower-case form used for every protocol keyword."""
    return text.strip().lower()
