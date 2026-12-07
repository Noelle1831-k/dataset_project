"""Line tokenizer and bounded scalar decoders for the minutes protocol."""

import re
from typing import Dict, List, Tuple

KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")
NAME_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9_.-]*$")
INT_RE = re.compile(r"^-[0-9]+$|^[0-9]+$")
DATE_RE = re.compile(r"^[0-9]{8}$")
MAX_LINE = 4096


class InputError(Exception):
    """Stable protocol error carrying one public error code."""

    def __init__(self, code: str, detail: str = "") -> None:
        super().__init__(code)
        self.code = code
        self.detail = detail


def split_line(line: str) -> List[str]:
    """Split a line into tokens, rejecting overlong input."""
    if len(line) > MAX_LINE:
        raise InputError("SYNTAX", "line-too-long")
    return line.strip().split()


def valid_name(value: str, maximum: int, code: str = "ARG") -> str:
    """Validate a single safe word token."""
    if not value or len(value) > maximum or not NAME_RE.match(value):
        raise InputError(code, "bad-name")
    return value


def parse_int(text: str, low: int, high: int) -> int:
    """Decode a bounded base-10 integer."""
    if not INT_RE.match(text):
        raise InputError("ARG", "not-integer")
    value = int(text)
    if value < low or value > high:
        raise InputError("RANGE", "integer-range")
    return value


def parse_date(text: str) -> int:
    """Decode a calendar date, including leap-year validation."""
    if not DATE_RE.match(text):
        raise InputError("ARG", "date-format")
    year, month, day = int(text[0:4]), int(text[4:6]), int(text[6:8])
    if year < 2000 or year > 2099:
        raise InputError("RANGE", "date-range")
    days = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    if (year % 4 == 0 and year % 100 != 0) or year % 400 == 0:
        days[1] = 29
    if month < 1 or month > 12 or day < 1 or day > days[month - 1]:
        raise InputError("RANGE", "date-calendar")
    return int(text)


def decode_command(line: str) -> Tuple[str, Dict[str, str]]:
    """Decode one command and its unique key=value argument map."""
    tokens = split_line(line)
    if not tokens:
        raise InputError("SYNTAX", "empty-command")
    command = tokens[0].upper()
    if "=" in command or not command.isalpha() or not command.isascii():
        raise InputError("SYNTAX", "bad-command")
    args: Dict[str, str] = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise InputError("SYNTAX", "bad-argument")
        key, value = token.split("=")
        key = key.lower()
        if not KEY_RE.match(key) or not value:
            raise InputError("SYNTAX", "bad-key-value")
        if key in args:
            raise InputError("SYNTAX", "duplicate-key")
        args[key] = value
    return command, args
