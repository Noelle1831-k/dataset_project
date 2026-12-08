"""Input tokenization and strict scalar decoding."""
from __future__ import annotations

class InputError(Exception):
    """Carries a stable ERR code across the engine."""
    def __init__(self, code: str):
        super().__init__(code)
        self.code = code

def tokenize(line: str) -> list[str]:
    """Split a protocol line on ASCII whitespace."""
    return line.strip().split()

def split_command(tokens: list[str]) -> tuple[str, list[str]]:
    """Separate the upper-cased verb from its argument tokens."""
    if not tokens:
        return "", []
    return tokens[0].upper(), tokens[1:]

IDENT_CHARS = set("abcdefghijklmnopqrstuvwxyz0123456789_-")

def parse_identifier(text: str, code: str = "ARG") -> str:
    """Decode a short canonical identifier."""
    if not text or len(text) > 12:
        raise InputError(code)
    lowered = text.lower()
    if any(ch not in IDENT_CHARS for ch in lowered):
        raise InputError(code)
    return lowered

def parse_int(text: str, low: int, high: int, code: str = "ARG") -> int:
    """Decode one bounded base-10 integer."""
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        raise InputError("TYPE")
    if value < low or value > high:
        raise InputError(code)
    return value

def parse_kv(tokens: list[str], allowed: set[str]) -> dict[str, str]:
    """Decode unique key=value options."""
    result: dict[str, str] = {}
    for token in tokens:
        if "=" not in token:
            raise InputError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if key not in allowed or key in result or value == "":
            raise InputError("SYNTAX")
        result[key] = value
    return result

def require_arity(tokens: list[str], count: int) -> None:
    """Enforce an exact positional argument count."""
    if len(tokens) != count:
        raise InputError("SYNTAX")
