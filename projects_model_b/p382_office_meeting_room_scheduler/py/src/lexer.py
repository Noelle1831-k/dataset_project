"""Line tokenizer and strict scalar decoders for the room protocol."""

from dataclasses import dataclass, field

ERR_SYNTAX = "SYNTAX"
ERR_ARG = "ARG"
INT_LIMIT = 1_000_000_000


class LexError(Exception):
    """Carries a protocol error code without terminating the CLI."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class ParsedLine:
    """A command plus unique key/value arguments."""

    command: str
    args: dict = field(default_factory=dict)


def _is_name(text):
    return bool(text) and all(ch.isupper() or ch.isdigit() or ch == "_" for ch in text)


def _is_key(text):
    return bool(text) and all(ch.isalnum() or ch == "_" for ch in text)


def decode_int(text):
    """Decode a bounded base-10 integer with a strict sign rule."""
    raw = text or ""
    sign = 1
    body = raw
    if body.startswith("-"):
        sign = -1
        body = body[1:]
    if not body or not body.isdigit():
        raise LexError(ERR_ARG)
    value = sign * int(body)
    if abs(value) > INT_LIMIT:
        raise LexError(ERR_ARG)
    return value


def decode_id(text, maximum=16):
    """Validate a command identifier (letters, digits, dash, underscore)."""
    if not text or len(text) > maximum:
        raise LexError(ERR_ARG)
    if not all(ch.isalnum() or ch in "_-" for ch in text):
        raise LexError(ERR_ARG)
    return text


def parse_line(line):
    """Parse one non-blank line; return None for an ignored blank line."""
    stripped = line.strip()
    if not stripped:
        return None
    words = stripped.split()
    command = words[0]
    if not _is_name(command):
        raise LexError(ERR_SYNTAX)
    args = {}
    for word in words[1:]:
        if word.count("=") != 1:
            raise LexError(ERR_SYNTAX)
        key, value = word.split("=", 1)
        if not _is_key(key) or value == "":
            raise LexError(ERR_SYNTAX)
        if key in args:
            raise LexError(ERR_SYNTAX)
        args[key] = value
    return ParsedLine(command, args)


def require_keys(parsed, required, optional=()):
    """Reject missing or unknown keys before command-specific validation."""
    keys = set(parsed.args)
    required = set(required)
    optional = set(optional)
    if not required.issubset(keys) or not keys.issubset(required | optional):
        raise LexError(ERR_SYNTAX)
