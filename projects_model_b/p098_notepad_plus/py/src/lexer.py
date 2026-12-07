"""Line tokenizer and protocol-level validation helpers."""
from typing import Dict, Optional, Tuple

MAX_TEXT = 240
MAX_TITLE = 24
MAX_ID = 12


def tokenize(line: str) -> list[str]:
    """Split a protocol line on whitespace."""
    return line.strip().split()


def parse_line(line: str) -> Tuple[Optional[str], Dict[str, str], Optional[str]]:
    """Return (verb, fields, error_code) without raising exceptions."""
    parts = tokenize(line)
    if not parts:
        return None, {}, "SYNTAX"
    verb = parts[0].upper()
    fields: Dict[str, str] = {}
    for token in parts[1:]:
        if "=" not in token:
            return None, {}, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or key in fields:
            return None, {}, "SYNTAX"
        fields[key] = value
    return verb, fields, None


def parse_int(value: Optional[str], low: int, high: int) -> Optional[int]:
    """Parse a bounded decimal integer, returning None on any violation."""
    if value is None or value == "":
        return None
    sign = 1
    body = value
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if not body or not all(ch.isdigit() and ch.isascii() for ch in body):
        return None
    number = sign * int(body)
    if number < low or number > high:
        return None
    return number


def clean_keys(fields: Dict[str, str], allowed: set[str]) -> bool:
    """Reject unknown protocol fields."""
    return all(key in allowed for key in fields)


def require_fields(fields: Dict[str, str], names: tuple[str, ...]) -> bool:
    """Check that every required key is present and non-empty."""
    return all(fields.get(name, "") != "" for name in names)


def decode_text(raw: str) -> str:
    """Decode the underscore/tilde content encoding."""
    return raw.replace("~", "\n").replace("_", " ")


def text_token_ok(raw: str) -> bool:
    """Validate encoded content characters and decoded size."""
    if len(decode_text(raw)) > MAX_TEXT:
        return False
    return all(32 <= ord(ch) <= 126 for ch in raw)


def theme_ok(value: str) -> bool:
    return value in ("light", "dark", "solar", "mono")


def status_ok(value: str) -> bool:
    return value in ("active", "archived")


def id_ok(value: str) -> bool:
    """Identifiers are short, ASCII, and begin with a letter."""
    if not 1 <= len(value) <= MAX_ID or not value[0].isalpha() or not value[0].isascii():
        return False
    return all((ch.isalnum() and ch.isascii()) or ch == "_" for ch in value)


def title_ok(value: str) -> bool:
    if not 1 <= len(value) <= MAX_TITLE:
        return False
    return all((ch.isalnum() and ch.isascii()) or ch in "_-" for ch in value)
