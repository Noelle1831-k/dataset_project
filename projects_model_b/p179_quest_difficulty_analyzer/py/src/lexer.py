"""Line tokenization and strict field decoders for the quest engine."""

from dataclasses import dataclass
from typing import List, Optional


@dataclass(frozen=True)
class CommandLine:
    """A non-empty input line split into a command and positional fields."""

    command: str
    fields: List[str]


def read_command(raw: str) -> Optional[CommandLine]:
    """Return a parsed line, or None when the line contains only whitespace."""
    text = raw.strip()
    if not text:
        return None
    pieces = text.split()
    return CommandLine(pieces[0].upper(), pieces[1:])


def is_identifier(text: str) -> bool:
    """Accept short lowercase alphanumeric quest identifiers."""
    if not text or len(text) > 12 or not text[0].islower():
        return False
    return all(ch.isdigit() or ("a" <= ch <= "z") for ch in text)


def parse_int(text: str) -> Optional[int]:
    """Decode a non-negative decimal integer without accepting signs or spaces."""
    if not text or len(text) > 18 or not text.isdigit():
        return None
    return int(text, 10)


def bounded_int(text: str, low: int, high: int) -> Optional[int]:
    """Decode an integer and enforce an inclusive range."""
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def require_arity(fields: List[str], count: int) -> bool:
    """Check positional arity before domain-level decoding."""
    return len(fields) == count
