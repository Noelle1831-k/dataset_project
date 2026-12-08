"""Strict token and scalar decoding for the scale protocol."""
import re
from typing import Dict, Iterable, Optional, Tuple

INT_RE = re.compile(r"^-?[0-9]+$")
ID_RE = re.compile(r"^[A-Za-z0-9_]+$")


class CommandError(Exception):
    """A recoverable line-level command failure."""

    def __init__(self, code: str):
        super().__init__(code)
        self.code = code


def tokenize(line: str) -> Tuple[str, Dict[str, str]]:
    """Split a command line into an uppercase verb and lowercase key/value pairs."""
    parts = line.split()
    if not parts:
        raise CommandError("EMPTY")
    verb = parts[0].upper()
    if "=" in verb:
        raise CommandError("SYNTAX")
    params: Dict[str, str] = {}
    for part in parts[1:]:
        if "=" not in part:
            raise CommandError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or not value or key in params:
            raise CommandError("SYNTAX")
        params[key] = value
    return verb, params


def require_keys(params: Dict[str, str], allowed: Iterable[str], required: Iterable[str] = ()) -> None:
    """Reject unknown or missing command parameters."""
    allowed_set = set(allowed)
    if any(key not in allowed_set for key in params):
        raise CommandError("ARG")
    if any(key not in params for key in required):
        raise CommandError("ARG")


def text_arg(params: Dict[str, str], key: str, default: Optional[str] = None) -> str:
    """Read a non-empty textual value."""
    if key not in params:
        if default is None:
            raise CommandError("ARG")
        return default
    value = params[key]
    if not value:
        raise CommandError("ARG")
    return value


def int_arg(params: Dict[str, str], key: str, default: Optional[int] = None) -> int:
    """Parse a canonical decimal integer, without signs other than a leading minus."""
    if key not in params:
        if default is None:
            raise CommandError("ARG")
        return default
    token = params[key]
    if not INT_RE.match(token):
        raise CommandError("ARG")
    return int(token)


def bounded_int(params: Dict[str, str], key: str, minimum: int, maximum: int,
                default: Optional[int] = None) -> int:
    """Parse an integer and enforce an inclusive range."""
    value = int_arg(params, key, default)
    if value < minimum or value > maximum:
        raise CommandError("RANGE")
    return value


def id_arg(params: Dict[str, str], key: str = "id") -> str:
    """Validate an entity identifier."""
    value = text_arg(params, key)
    if len(value) > 24 or not ID_RE.match(value):
        raise CommandError("ARG")
    return value


def lower_arg(params: Dict[str, str], key: str) -> str:
    """Read a case-folded symbolic token."""
    value = text_arg(params, key).lower()
    if not value.isascii():
        raise CommandError("ARG")
    return value
