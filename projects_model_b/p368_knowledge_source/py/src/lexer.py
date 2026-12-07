"""Line tokenizer and scalar decoders for the knowledge-source protocol."""

import re

TOKEN_RE = re.compile(r"^[A-Za-z0-9_-]+$")
INT_RE = re.compile(r"^-?[0-9]+$")


class LexError(Exception):
    """A recoverable syntax, argument, or range failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Split a command into an upper-case verb and a key/value map."""
    text = line.strip()
    if not text:
        return "", {}, None
    parts = text.split()
    verb = parts[0].upper()
    if not TOKEN_RE.match(parts[0]):
        return "", {}, "SYNTAX"
    fields = {}
    for part in parts[1:]:
        if "=" not in part:
            return "", {}, "SYNTAX"
        key, value = part.split("=", 1)
        if not key or not value or not TOKEN_RE.match(key) or not TOKEN_RE.match(value):
            return "", {}, "SYNTAX"
        key = key.lower()
        if key in fields:
            return "", {}, "ARG"
        fields[key] = value
    return verb, fields, None


def decode_int(raw, low, high):
    """Decode a bounded base-10 integer without implicit coercion."""
    if not INT_RE.match(raw):
        raise LexError("SYNTAX")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("DOMAIN")
    return value


def decode_id(raw):
    """Normalize a source identifier and reject unsafe shapes."""
    if not TOKEN_RE.match(raw) or len(raw) > 12 or "_" not in raw and not raw.isalnum():
        raise LexError("SYNTAX")
    return raw.upper()


def require_keys(fields, required):
    """Validate the exact required key set for a command."""
    if set(fields) != set(required):
        raise LexError("ARG")
    return [fields[name] for name in required]


def optional_keys(fields, allowed):
    """Reject any optional key outside the command's declared surface."""
    if set(fields) - set(allowed):
        raise LexError("ARG")
    return fields
