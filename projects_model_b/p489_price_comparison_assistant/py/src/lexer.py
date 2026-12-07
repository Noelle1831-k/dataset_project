"""Lexical decoding helpers shared by the price-comparison command loop."""
from __future__ import annotations

MAX_TOKENS = 32
TOKEN_LIMIT = 64
IDENT_CHARS = frozenset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line: str) -> list[str]:
    """Split one input line on ASCII whitespace without quoting."""
    return line.strip().split()


def normalize_command(raw: str) -> str:
    """Commands are case-insensitive; entity values remain case-sensitive."""
    return raw.upper()


def parse_int(raw: str) -> int | None:
    """Decode a strict decimal integer, returning None for malformed text."""
    if not raw or len(raw) > 12:
        return None
    digits = raw[1:] if raw.startswith("-") else raw
    if not digits or not all("0" <= ch <= "9" for ch in digits):
        return None
    return int(raw)


def split_pair(token: str) -> tuple[str, str] | None:
    """Split a key=value option exactly once."""
    if token.count("=") != 1:
        return None
    key, value = token.split("=", 1)
    if not key or not value:
        return None
    return key, value


def valid_ident(raw: str, max_len: int) -> bool:
    """Validate a bounded identifier without locale-dependent rules."""
    return 0 < len(raw) <= max_len and all(ch in IDENT_CHARS for ch in raw)


def token_budget_ok(tokens: list[str]) -> bool:
    """Reject pathological lines before command dispatch."""
    return 0 < len(tokens) <= MAX_TOKENS
