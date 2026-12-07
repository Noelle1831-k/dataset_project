"""Tokenization and typed decoding for the health CLI line protocol."""
from dataclasses import dataclass
from typing import Dict, Optional, Tuple


@dataclass
class ParsedLine:
    """A command name plus unique lowercase key/value fields."""
    command: str
    fields: Dict[str, str]


def tokenize(line: str) -> list[str]:
    """Split on whitespace, tolerating surrounding spaces."""
    return line.strip().split()


def decode_int(text: Optional[str]) -> Optional[int]:
    """Decode a base-10 integer, returning None for malformed values."""
    if text is None:
        return None
    try:
        return int(text, 10)
    except (TypeError, ValueError):
        return None


def is_identifier(text: str, max_len: int) -> bool:
    """Check the compact alphanumeric identifier vocabulary."""
    if not text or len(text) > max_len:
        return False
    return all(ch.isalnum() or ch in "_-" for ch in text)


def validate_keys(fields: Dict[str, str], required: tuple[str, ...],
                  optional: tuple[str, ...] = ()) -> Optional[str]:
    """Return an error code when required/optional keys do not match."""
    allowed = set(required) | set(optional)
    for key in required:
        if key not in fields:
            return "ERR ARG"
    for key in fields:
        if key not in allowed:
            return "ERR ARG"
    return None


def parse_line(line: str) -> Tuple[Optional[ParsedLine], Optional[str]]:
    """Parse one non-blank line without mutating any state."""
    tokens = tokenize(line)
    if not tokens:
        return None, None
    command = tokens[0]
    if not command.isalpha() or not command.isupper():
        return None, "ERR SYNTAX"
    fields: Dict[str, str] = {}
    for token in tokens[1:]:
        if "=" not in token:
            return None, "ERR SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None, "ERR SYNTAX"
        if not all(ch.isalpha() and ch.islower() for ch in key):
            return None, "ERR SYNTAX"
        fields[key] = value
    return ParsedLine(command, fields), None
