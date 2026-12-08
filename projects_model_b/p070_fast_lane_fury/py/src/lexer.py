"""Line tokenizer and strict primitive decoders for Fast Lane Fury."""

from dataclasses import dataclass, field


@dataclass
class Parsed:
    """A tokenized command line, optionally carrying a syntax error."""

    command: str
    params: dict = field(default_factory=dict)
    error: str | None = None


def _ascii_word(text: str) -> bool:
    return bool(text) and all(("a" <= ch <= "z") or ("A" <= ch <= "Z") for ch in text)


def _ascii_key(text: str) -> bool:
    if not text or not ("a" <= text[0] <= "z"):
        return False
    return all(("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_" for ch in text)


def parse_uint(value: str):
    """Decode a non-negative decimal without accepting signs or suffixes."""
    if not value or not value.isascii() or not value.isdigit():
        return None
    number = int(value)
    return number if number <= 1_000_000_000 else None


def parse_line(line: str):
    """Tokenize one line, returning None for a blank line."""
    stripped = line.strip()
    if not stripped:
        return None
    parts = stripped.split()
    if not parts or not _ascii_word(parts[0]):
        return Parsed("", {}, "SYNTAX")
    command = parts[0].upper()
    params = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return Parsed(command, params, "SYNTAX")
        key, value = token.split("=", 1)
        if not _ascii_key(key) or not value or key in params:
            return Parsed(command, params, "SYNTAX")
        params[key] = value
    return Parsed(command, params)


def require_keys(parsed: Parsed, required: tuple, optional: tuple = ()) -> bool:
    """Check an exact key set before any state mutation."""
    if parsed.error is not None:
        return False
    allowed = set(required) | set(optional)
    return set(parsed.params) <= allowed and all(key in parsed.params for key in required)
