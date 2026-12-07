"""Line-protocol tokenization and typed argument decoding."""

LANGS = ("py", "js", "cpp", "c")
GRADES = ("CLEAN", "WARN", "COMPLEX", "RAW")
CODE_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789{}();=+-*/%<>!&|.,:_'\"[]#?")


class ProtocolError(Exception):
    """A recoverable protocol or domain validation error."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Split a non-empty line into an uppercase command and key/value map."""
    parts = line.strip().split()
    if not parts:
        raise ProtocolError("SYNTAX")
    command = parts[0].upper()
    params = {}
    for token in parts[1:]:
        if "=" not in token:
            raise ProtocolError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in params:
            raise ProtocolError("SYNTAX")
        params[key] = value
    return command, params


def require_keys(params, allowed, required=()):
    """Reject unknown keys and enforce required names."""
    if any(key not in allowed for key in params):
        raise ProtocolError("SYNTAX")
    if any(key not in params for key in required):
        raise ProtocolError("SYNTAX")
    return params


def parse_int(value, minimum, maximum):
    """Decode a bounded base-10 integer without accepting signs or padding."""
    if not isinstance(value, str) or not value or not value.isdigit():
        raise ProtocolError("ARG")
    if len(value) > 12:
        raise ProtocolError("RANGE")
    number = int(value, 10)
    if number < minimum or number > maximum:
        raise ProtocolError("RANGE")
    return number


def parse_id(value):
    """Validate a compact entity identifier."""
    if not value or len(value) > 16 or any(not (ch.isalnum() or ch in "_-") for ch in value):
        raise ProtocolError("ARG")
    return value


def parse_lang(value):
    """Normalize and validate a supported source language."""
    language = value.lower()
    if language not in LANGS:
        raise ProtocolError("ARG")
    return language


def parse_code(value):
    """Validate a whitespace-free compact source token."""
    if not value or len(value) > 160 or any(ch not in CODE_CHARS for ch in value):
        raise ProtocolError("ARG")
    return value
