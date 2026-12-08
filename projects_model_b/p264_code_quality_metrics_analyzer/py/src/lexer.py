"""Line tokenization and strict primitive decoding for the analyzer protocol."""
from dataclasses import dataclass, field
from typing import Optional


@dataclass
class ParsedLine:
    """A command followed by validated key=value tokens."""
    command: str
    args: dict[str, str] = field(default_factory=dict)
    error: Optional[str] = None


def tokenize(raw: str) -> Optional[ParsedLine]:
    """Split one protocol line; return None for blank input."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0].upper()
    args: dict[str, str] = {}
    error: Optional[str] = None
    for token in parts[1:]:
        if token.count("=") != 1:
            error = "ERR BAD_ARGS"
            continue
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            error = "ERR BAD_ARGS"
            continue
        args[key] = value
    return ParsedLine(command, args, error)


def parse_integer(text: str) -> Optional[int]:
    """Decode an optionally signed decimal integer without floating point."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None
    try:
        return int(text, 10)
    except ValueError:
        return None


def valid_id(value: str) -> bool:
    """Accept only compact ASCII registry identifiers."""
    if not 1 <= len(value) <= 16:
        return False
    return all(ch.isascii() and (ch.isalnum() or ch == "_") for ch in value)


def exact_keys(line: ParsedLine, keys: tuple[str, ...]) -> bool:
    """Require exactly the named keys, with no extras or omissions."""
    return not line.error and set(line.args) == set(keys)
