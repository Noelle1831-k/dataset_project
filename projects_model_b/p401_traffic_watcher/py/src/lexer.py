"""Line tokenizer and typed argument decoding for the traffic protocol."""
import re

_INT_RE = re.compile(r"^[+-]?[0-9]+$")
_WORD_RE = re.compile(r"^[A-Za-z][A-Za-z0-9]*$")
_ID_RE = re.compile(r"^[A-Za-z0-9_.:-]+$")


class LexError(Exception):
    """A request-level error carrying a stable protocol code."""

    def __init__(self, code, detail=""):
        super().__init__(detail)
        self.code = code


def split_tokens(line):
    """Split one physical input line into whitespace-delimited tokens."""
    return line.strip().split()


def _parse_pairs(tokens):
    params = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX", "argument is not key=value")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX", "empty key or value")
        key = key.lower()
        if key in params:
            raise LexError("SYNTAX", "duplicate key")
        params[key] = value
    return params


def parse_line(line):
    """Return (verb, params) or None for a blank line."""
    tokens = split_tokens(line)
    if not tokens:
        return None
    verb = tokens[0].upper()
    if not _WORD_RE.match(verb):
        raise LexError("SYNTAX", "invalid command spelling")
    params = _parse_pairs(tokens[1:])
    return verb, params


def ensure_keys(params, allowed):
    """Reject every parameter outside the command's fixed key set."""
    for key in params:
        if key not in allowed:
            raise LexError("ARG", "unknown key " + key)


def parse_int(params, key, default=None, low=None, high=None, required=False):
    """Decode an exact base-10 integer and enforce inclusive numeric bounds."""
    if key not in params:
        if required:
            raise LexError("ARG", "missing key " + key)
        return default
    text = params[key]
    if not _INT_RE.match(text):
        raise LexError("ARG", key + " must be an integer")
    value = int(text, 10)
    if low is not None and value < low:
        raise LexError("RANGE", key + " below minimum")
    if high is not None and value > high:
        raise LexError("RANGE", key + " above maximum")
    return value


def parse_id(params, key="id"):
    """Decode a compact identifier token."""
    if key not in params:
        raise LexError("ARG", "missing key " + key)
    value = params[key]
    if not _ID_RE.match(value):
        raise LexError("ARG", key + " has invalid characters")
    return value


def parse_name(params, key="name"):
    """Decode a non-empty compact display name."""
    if key not in params:
        raise LexError("ARG", "missing key " + key)
    value = params[key]
    if not _ID_RE.match(value):
        raise LexError("ARG", key + " has invalid characters")
    return value
