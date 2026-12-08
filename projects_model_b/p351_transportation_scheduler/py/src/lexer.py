"""Tokenizer and integer/token decoders for the line protocol."""
from typing import Dict, List, Tuple


class LexError(Exception):
    """Protocol-level failure carrying a canonical ERR code."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


def tokenize(line: str) -> List[str]:
    """Split a command line on whitespace."""
    return line.strip().split()


def parse_pairs(tokens: List[str]) -> Dict[str, str]:
    """Decode strict key=value tokens without duplicate keys."""
    pairs: Dict[str, str] = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("ERR SYNTAX")
        key, value = token.split("=")
        if not key or not value or key in pairs:
            raise LexError("ERR SYNTAX")
        if any(not (ch.isalnum() or ch == "_") for ch in key):
            raise LexError("ERR SYNTAX")
        pairs[key] = value
    return pairs


def parse_int(text: str, low: int, high: int) -> int:
    """Parse a bounded signed base-10 integer without floats."""
    if not text or text in ("+", "-"):
        raise LexError("ERR BAD_ARG")
    sign = -1 if text[0] == "-" else 1
    digits = text[1:] if text[0] in "+-" else text
    if not digits.isdigit():
        raise LexError("ERR BAD_ARG")
    value = sign * int(digits)
    if value < low or value > high:
        raise LexError("ERR BAD_ARG")
    return value


def parse_token(text: str, limit: int = 32) -> str:
    """Validate a compact identifier or place token."""
    if len(text) < 1 or len(text) > limit:
        raise LexError("ERR BAD_ARG")
    if any(not (ch.isalnum() or ch in "_-") for ch in text):
        raise LexError("ERR BAD_ARG")
    return text


def require_exact(pairs: Dict[str, str], keys: Tuple[str, ...]) -> None:
    """Require exactly the supplied key set."""
    if any(key not in pairs for key in keys):
        raise LexError("ERR BAD_ARG")
    if any(key not in keys for key in pairs):
        raise LexError("ERR BAD_FIELD")


def optional_keys(pairs: Dict[str, str], keys: Tuple[str, ...]) -> None:
    """Reject keys outside an allowed optional set."""
    if any(key not in keys for key in pairs):
        raise LexError("ERR BAD_FIELD")
