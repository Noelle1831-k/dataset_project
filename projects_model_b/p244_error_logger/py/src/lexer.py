"""Whitespace tokenizer and strict scalar decoders for the logger CLI."""
from typing import Dict, Optional, Tuple

COMMANDS = {
    "REGISTER", "UPDATE", "RESOLVE", "FILTER", "LEADERBOARD",
    "REPORT", "ROLLBACK", "INSPECT", "EXIT", "QUIT",
}
NAME_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
MSG_CHARS = NAME_CHARS | set(".:/")
MAX_TOKENS = 9
MAX_INT = 100000


class ParseError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


def decode_name(value: str, limit: int = 24) -> str:
    """Normalize and validate an identifier or label."""
    text = value.strip().upper()
    if not text or len(text) > limit:
        raise ParseError("ARG")
    if any(ch not in NAME_CHARS for ch in text):
        raise ParseError("ARG")
    return text


def decode_message(value: str) -> str:
    """Validate a compact one-token message."""
    text = value.strip().upper()
    if not text or len(text) > 40:
        raise ParseError("ARG")
    if any(ch not in MSG_CHARS for ch in text):
        raise ParseError("ARG")
    return text


def decode_int(value: str, minimum: int = 0, maximum: int = MAX_INT) -> int:
    """Decode a non-negative base-10 integer with explicit bounds."""
    if not value or len(value) > 9 or not value.isdigit():
        raise ParseError("ARG")
    number = int(value)
    if number < minimum or number > maximum:
        raise ParseError("RANGE")
    return number


def tokenize(line: str) -> Tuple[Optional[str], Dict[str, str]]:
    """Split a protocol line into an upper command and unique key=value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, {}
    command = parts[0].upper()
    if command not in COMMANDS:
        raise ParseError("UNKNOWN")
    if len(parts) > MAX_TOKENS:
        raise ParseError("SYNTAX")
    args: Dict[str, str] = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or key in args or not value:
            raise ParseError("SYNTAX")
        args[key] = value
    return command, args


def require_keys(args: Dict[str, str], allowed: Tuple[str, ...], required: Tuple[str, ...] = ()) -> None:
    """Reject unknown and missing argument names before domain work."""
    if any(key not in allowed for key in args):
        raise ParseError("ARG")
    if any(key not in args for key in required):
        raise ParseError("ARG")
