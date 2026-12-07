"""Line tokenizer plus typed numeric/token decoders for the scheduler protocol."""

MAX_ID_LEN = 16
ID_CHARS = frozenset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class LexError(Exception):
    """Syntax or bounds failure carrying a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def split_pairs(tokens):
    """Decode key=value tokens into a dict, rejecting malformed pairs."""
    pairs = {}
    for tok in tokens:
        pos = tok.find("=")
        if pos <= 0 or pos == len(tok) - 1:
            raise LexError("SYNTAX")
        key = tok[:pos]
        val = tok[pos + 1:]
        if key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = val
    return pairs


def require(pairs, keys):
    """Ensure every required key is present exactly once."""
    for key in keys:
        if key not in pairs:
            raise LexError("ARG_COUNT")


def reject_unknown(pairs, allowed):
    """Reject any key outside the command specific allow-list."""
    for key in pairs:
        if key not in allowed:
            raise LexError("SYNTAX")


def parse_int(text, lo, hi, code="BAD_INT"):
    """Decode a decimal integer and enforce an inclusive range."""
    body = text[1:] if text[:1] in ("-", "+") else text
    if not body or not body.isdigit():
        raise LexError(code)
    value = int(text)
    if value < lo or value > hi:
        raise LexError(code)
    return value


def parse_id(text):
    """Validate an entity identifier token."""
    if not text or len(text) > MAX_ID_LEN:
        raise LexError("BAD_ID")
    for ch in text:
        if ch not in ID_CHARS:
            raise LexError("BAD_ID")
    return text


def as_upper_token(text):
    """Normalise a command verb without accepting empty input."""
    if not text:
        raise LexError("EMPTY")
    return text.upper()
