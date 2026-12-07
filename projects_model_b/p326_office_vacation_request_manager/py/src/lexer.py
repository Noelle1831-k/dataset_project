"""Line protocol lexer and typed scalar decoders."""

from __future__ import annotations


class ProtocolError(Exception):
    """Signals a protocol-level error with a canonical code."""

    def __init__(self, code: str):
        super().__init__(code)
        self.code = code


MAX_ARGS = 16
MAX_TOKEN_LEN = 64


def tokenize(line: str):
    """Split one input line into an upper-case command and raw arguments."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > MAX_ARGS + 1:
        raise ProtocolError("SYNTAX")
    command = parts[0]
    if "=" in command or not command.isalnum() or len(command) > 12:
        raise ProtocolError("SYNTAX")
    return command.upper(), parts[1:]


def parse_args(raw_parts) -> dict:
    """Decode key=value argument tokens, rejecting duplicates and gaps."""
    if len(raw_parts) > MAX_ARGS:
        raise ProtocolError("SYNTAX")
    args = {}
    for token in raw_parts:
        if "=" not in token or len(token) > MAX_TOKEN_LEN:
            raise ProtocolError("SYNTAX")
        key, value = token.split("=", 1)
        if not key.isalpha() or not key.islower() or not value:
            raise ProtocolError("SYNTAX")
        if key in args:
            raise ProtocolError("SYNTAX")
        args[key] = value
    return args


def require_keys(args: dict, required, optional=()) -> None:
    """Enforce the exact command key set."""
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            raise ProtocolError("ARG")
    for key in required:
        if key not in args:
            raise ProtocolError("ARG")


def parse_i64(text: str, low: int, high: int) -> int:
    """Parse a bounded non-negative base-10 integer."""
    if not text.isdigit() or len(text) > 12:
        raise ProtocolError("ARG")
    value = int(text, 10)
    if value < low or value > high:
        raise ProtocolError("ARG")
    return value


def valid_text(text: str, maximum: int) -> bool:
    """Accept compact alphanumeric identifiers and labels."""
    if not text or len(text) > maximum:
        return False
    return all(ch.isalnum() or ch in "_-" for ch in text)


def parse_text(text: str, maximum: int) -> str:
    """Validate and return a compact label."""
    if not valid_text(text, maximum):
        raise ProtocolError("ARG")
    return text


def date_ordinal(year: int, month: int, day: int) -> int:
    """Return a monotone integer ordinal for a valid civil date."""
    y = year - (1 if month <= 2 else 0)
    era = y // 400
    yoe = y - era * 400
    mp = month + (-3 if month > 2 else 9)
    doy = (153 * mp + 2) // 5 + day - 1
    doe = yoe * 365 + yoe // 4 - yoe // 100 + doy
    return era * 146097 + doe - 719468


def parse_date(text: str) -> int:
    """Validate YYYYMMDD and return its civil ordinal."""
    if len(text) != 8 or not text.isdigit():
        raise ProtocolError("ARG")
    year = int(text[0:4], 10)
    month = int(text[4:6], 10)
    day = int(text[6:8], 10)
    if year < 2000 or year > 2099 or month < 1 or month > 12 or day < 1:
        raise ProtocolError("ARG")
    leap = year % 4 == 0 and (year % 100 != 0 or year % 400 == 0)
    limits = [31, 29 if leap else 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    if day > limits[month - 1]:
        raise ProtocolError("ARG")
    return date_ordinal(year, month, day)
