"""Line tokenizer plus typed identifier and bounded-integer decoders."""
import re

CMD_MAX = 16
ARG_MAX = 8
ID_MAX = 24
TITLE_MAX = 40
VALUE_MAX = 47

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,%d}$" % ID_MAX)
TITLE_RE = re.compile(r"^[A-Za-z0-9_.:-]{1,%d}$" % TITLE_MAX)
INT_RE = re.compile(r"^[+-]?[0-9]{1,12}$")


class LexError(Exception):
    """Carries a canonical error code consumed by the CLI router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line into an upper-cased command and ordered key/value pairs."""
    parts = line.strip().split()
    if not parts:
        raise LexError("EMPTY")
    if len(parts[0]) > CMD_MAX:
        raise LexError("BAD_TOKEN")
    cmd = parts[0].upper()
    pairs = []
    for part in parts[1:]:
        if len(part) > VALUE_MAX + 17:
            raise LexError("BAD_ARG")
        if "=" not in part:
            raise LexError("SYNTAX")
        key, _, val = part.partition("=")
        if not key or not val or len(key) > 16:
            raise LexError("SYNTAX")
        pairs.append((key.lower(), val))
        if len(pairs) > ARG_MAX:
            raise LexError("BAD_ARG")
    return cmd, pairs


def collect(pairs, allowed):
    """Build an argument dict while rejecting unknown or repeated keys."""
    args = {}
    for key, val in pairs:
        if key not in allowed:
            raise LexError("BAD_ARG")
        if key in args:
            raise LexError("BAD_ARG")
        args[key] = val
    return args


def require(args, keys):
    """Fail with MISSING_ARG unless every listed key was supplied."""
    for key in keys:
        if key not in args:
            raise LexError("MISSING_ARG")


def decode_int(raw, lo, hi):
    """Decode a bounded decimal integer using exact integer arithmetic."""
    if not INT_RE.match(raw):
        raise LexError("BAD_INT")
    value = int(raw, 10)
    if value < lo or value > hi:
        raise LexError("RANGE")
    return value


def valid_id(raw):
    """Validate a task identifier token."""
    if not ID_RE.match(raw):
        raise LexError("BAD_TOKEN")
    return raw


def valid_title(raw):
    """Validate a task title token (whitespace-free by construction)."""
    if not TITLE_RE.match(raw):
        raise LexError("BAD_TOKEN")
    return raw
