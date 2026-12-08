"""Line lexer: token splitting, key=value decoding and bounded integer parsing."""

MAX_TOKENS = 12
MAX_KEY = 24
MAX_RAW = 24


class LexError(Exception):
    """Carries the canonical ERR code raised by a malformed line."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Return (command, tokens) or None for a blank / comment-only line."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        raise LexError("ERR BAD_TOKEN")
    return parts[0].upper(), parts[1:]


def decode_pairs(tokens):
    """Decode whitespace separated key=value tokens into a flat dict."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("ERR BAD_TOKEN")
        key, raw = token.split("=", 1)
        if not key or len(key) > MAX_KEY:
            raise LexError("ERR BAD_TOKEN")
        if key in pairs:
            raise LexError("ERR DUP_KEY")
        if raw == "" or len(raw) > MAX_RAW:
            raise LexError("ERR BAD_VALUE")
        pairs[key] = raw
    return pairs


def parse_int(raw, low, high):
    """Strict decimal integer decode with an inclusive bound check."""
    if raw is None:
        raise LexError("ERR MISSING_ARG")
    body = raw[1:] if raw[:1] == "-" else raw
    if not body or not body.isdigit():
        raise LexError("ERR BAD_TYPE")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ERR RANGE")
    return value


def parse_word(raw, allowed):
    """Decode a lowercase identifier and check it against a known set."""
    if raw is None:
        raise LexError("ERR MISSING_ARG")
    word = raw.lower()
    if not word.isalpha():
        raise LexError("ERR BAD_TYPE")
    if word not in allowed:
        raise LexError("ERR BAD_VALUE")
    return word


def optional_int(pairs, key, default, low, high):
    """Decode an optional bounded integer, falling back to the default."""
    if key not in pairs:
        return default
    return parse_int(pairs[key], low, high)
