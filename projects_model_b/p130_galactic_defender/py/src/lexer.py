"""Deterministic line tokenizer and scalar decoders for the CLI protocol."""

from __future__ import annotations


class LexError(Exception):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


def _valid_id(value: str, limit: int) -> bool:
    if not value or len(value) > limit:
        return False
    return all(ch.isalnum() or ch in "_-" for ch in value)


def split_line(line: str):
    """Return (uppercase command, lowercase-key dictionary), or None."""
    text = line.strip()
    if not text or text.startswith("#"):
        return None
    parts = text.split()
    if len(parts) > 9:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key.isalpha() or not value:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("DUPLICATE")
        fields[key] = value
    return command, fields


def parse_int(value: str, low: int, high: int) -> int:
    """Decode a bounded integer with an explicit sign-aware grammar."""
    if value is None or not value:
        raise LexError("BAD_ARG")
    body = value[1:] if value[0] in "+-" else value
    if not body.isdigit() or not body.isascii():
        raise LexError("BAD_ARG")
    number = int(value, 10)
    if number < low or number > high:
        raise LexError("BAD_ARG")
    return number


def parse_id(value: str, limit: int = 24) -> str:
    """Validate and normalize an entity identifier."""
    if not _valid_id(value, limit):
        raise LexError("BAD_ARG")
    return value.lower()


def require_keys(fields: dict, expected: set) -> None:
    """Reject missing or surplus key=value pairs in one guard."""
    if set(fields) != expected:
        raise LexError("BAD_ARG")
