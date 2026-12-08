"""Line tokenizer and strict scalar decoding for Turbo Drift."""

from dataclasses import dataclass

class LexError(Exception):
    """A lexical or validation error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code

@dataclass
class LexedLine:
    """A command name together with canonical key/value fields."""

    command: str
    fields: dict

def decode_int(text):
    """Decode a bounded decimal integer without accepting junk suffixes."""
    if not isinstance(text, str) or not text:
        raise LexError("BAD_ARG")
    body = text[1:] if text[0] == "-" else text
    if not body or not body.isdigit():
        raise LexError("BAD_ARG")
    value = int(text)
    if value < -2_000_000_000 or value > 2_000_000_000:
        raise LexError("BAD_ARG")
    return value

def decode_text(text, max_len=16):
    """Validate a compact identifier or display label."""
    if not isinstance(text, str) or not text or len(text) > max_len:
        raise LexError("BAD_ARG")
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            raise LexError("BAD_ARG")
    return text

def tokenize(line):
    """Split one physical line, enforcing exactly one '=' per argument."""
    stripped = line.strip()
    if not stripped:
        return None
    parts = stripped.split()
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or any(not (c.isalnum() or c == "_") for c in key) or not value:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return LexedLine(command, fields)

def require_keys(fields, required, optional=()):
    """Guard required and optional field sets for one command."""
    for key in required:
        if key not in fields:
            raise LexError("BAD_ARG")
    for key in fields:
        if key not in required and key not in optional:
            raise LexError("BAD_ARG")
    return True
