"""Line tokenizer and typed token decoders for the collection CLI."""
from __future__ import annotations

TOKEN_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
SEARCH_KEYS = {
    "id", "name", "folder", "tag", "cond",
    "minqty", "maxqty", "minvalue", "maxvalue",
    "sort", "order", "limit",
}
SORT_KEYS = {"id", "name", "value", "qty", "cond", "score"}
ORDERS = {"asc", "desc"}


class LexError(Exception):
    """Carries a stable machine-readable error code."""

    def __init__(self, code: str):
        super().__init__(code)
        self.code = code


def split_line(line: str) -> list[str]:
    """Split one protocol line on arbitrary whitespace."""
    return line.strip().split()


def decode_token(token: str, limit: int = 31) -> str:
    """Validate a compact entity token."""
    if not token or len(token) > limit or any(ch not in TOKEN_CHARS for ch in token):
        raise LexError("ARG")
    return token


def decode_int(token: str, low: int, high: int) -> int:
    """Decode a strict base-10 integer inside an inclusive range."""
    body = token[1:] if token[:1] in ("+", "-") else token
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(token, 10)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def split_query(token: str) -> tuple[str, str]:
    """Split one `key=value` search term at its first equals sign."""
    if "=" not in token:
        raise LexError("SYNTAX")
    key, value = token.split("=", 1)
    if key not in SEARCH_KEYS or not value:
        raise LexError("UNKNOWN")
    return key, value


def parse_search(tokens: list[str]) -> dict[str, str]:
    """Parse search predicates while rejecting duplicates and bad enums."""
    query: dict[str, str] = {}
    for token in tokens:
        key, value = split_query(token)
        if key in query:
            raise LexError("ARG")
        if key == "sort" and value not in SORT_KEYS:
            raise LexError("ARG")
        if key == "order" and value not in ORDERS:
            raise LexError("ARG")
        if key in {"minqty", "maxqty", "minvalue", "maxvalue", "limit"}:
            limits = (1, 999) if key in {"minqty", "maxqty"} else (0, 10000)
            if key == "limit":
                limits = (1, 100)
            decode_int(value, limits[0], limits[1])
        if key in {"id", "name", "folder", "tag"}:
            decode_token(value)
        query[key] = value
    low_qty = int(query.get("minqty", "1"))
    high_qty = int(query.get("maxqty", "999"))
    low_value = int(query.get("minvalue", "0"))
    high_value = int(query.get("maxvalue", "9999"))
    if low_qty > high_qty or low_value > high_value:
        raise LexError("RANGE")
    return query
