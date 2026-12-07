"""Line tokenizer, typed decoders and bounds validators for the CLI."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,16}$")
VAR_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,7}$")
INT_RE = re.compile(r"^-?(0|[1-9][0-9]*)$")
MAX_TOKENS = 12
MIN_INT = -1000
MAX_INT = 1000


class LexError(Exception):
    """Carries a machine readable error code back to the CLI router."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def split_line(raw):
    """Strip a raw stdin line and split it into whitespace tokens."""
    text = raw.strip()
    if not text:
        return []
    return text.split()


def split_command(tokens):
    """Return the upper-cased command verb and its remaining arguments."""
    if not tokens:
        return "", []
    return tokens[0].upper(), tokens[1:]


def decode_kv(tokens):
    """Decode strict key=value tokens into a dict, rejecting malformed pairs."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX", token)
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX", token)
        if key in pairs:
            raise LexError("DUP_KEY", key)
        pairs[key] = value
    return pairs


def parse_int(raw, low, high):
    """Parse a bounded decimal integer or raise ARG / RANGE."""
    if not INT_RE.match(raw):
        raise LexError("ARG", raw)
    value = int(raw)
    if value < low or value > high:
        raise LexError("RANGE", raw)
    return value


def parse_id(raw):
    """Validate an observation identifier."""
    if not ID_RE.match(raw):
        raise LexError("ARG", raw)
    return raw


def parse_var(raw):
    """Validate a variable (column) name."""
    if not VAR_RE.match(raw):
        raise LexError("ARG", raw)
    return raw


def parse_positive(raw, low, high, code):
    """Parse a bounded positive control integer with a dedicated error code."""
    if not INT_RE.match(raw):
        raise LexError("ARG", raw)
    value = int(raw)
    if value < low or value > high:
        raise LexError(code, raw)
    return value
