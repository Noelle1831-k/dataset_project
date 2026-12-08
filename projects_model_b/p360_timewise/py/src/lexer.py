"""Line tokenizer, scalar decoders, and syntax validation."""
from typing import List, Optional, Tuple


class CommandError(Exception):
    """Carries an ERR code through the command pipeline."""

    def __init__(self, code: str):
        super().__init__(code)
        self.code = code


def lex_line(raw: str) -> Optional[Tuple[str, List[str]]]:
    """Split one protocol line into an uppercase verb and its arguments."""
    line = raw.strip()
    if not line:
        return None
    parts = line.split()
    return parts[0].upper(), parts[1:]


def parse_int(token: str, low: int, high: int) -> int:
    """Decode a bounded base-10 integer or raise BAD_ARG."""
    body = token[1:] if token.startswith("-") else token
    if not body or not body.isdigit():
        raise CommandError("BAD_ARG")
    value = int(token)
    if value < low or value > high:
        raise CommandError("BAD_ARG")
    return value


def require_arity(args: List[str], expected: int) -> None:
    """Reject a token count that does not match the command signature."""
    if len(args) != expected:
        raise CommandError("SYNTAX")


def parse_name(token: str, limit: int) -> str:
    """Validate a compact task identifier or title token."""
    clean = token.replace("_", "").replace("-", "")
    if not clean.isascii() or not clean.isalnum() or len(token) > limit:
        raise CommandError("BAD_ARG")
    return token


def parse_status(token: str, allow_all: bool = False) -> str:
    """Normalize a status token and enforce the filter vocabulary."""
    value = token.upper()
    allowed = {"OPEN", "ACTIVE", "DONE"}
    if allow_all:
        allowed.add("ALL")
    if value not in allowed:
        raise CommandError("BAD_ARG")
    return value
