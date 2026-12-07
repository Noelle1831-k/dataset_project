"""Line tokenizing plus strict integer and identifier validation helpers."""
from typing import List, Optional

MAX_ID_LEN = 16
MAX_NAME_LEN = 24
IDENT_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-")

FIELD_ALIASES = {
    "loc": "loc",
    "lines": "loc",
    "cx": "cx",
    "complexity": "cx",
    "dup": "dup",
    "duplication": "dup",
    "cov": "cov",
    "coverage": "cov",
    "style": "style",
    "violations": "style",
}

FIELD_BOUNDS = {
    "loc": (1, 100000),
    "cx": (1, 1000),
    "dup": (0, 10000),
    "cov": (0, 10000),
    "style": (0, 1000),
}

NUMERIC_FIELDS = ("loc", "cx", "dup", "cov", "style", "score")


def split_fields(line: str) -> List[str]:
    return line.strip().split()


def is_blank(line: str) -> bool:
    stripped = line.strip()
    return len(stripped) == 0


def parse_int(token: str) -> Optional[int]:
    if not token:
        return None
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        return None
    idx = start
    while idx < len(token):
        ch = token[idx]
        if ch < "0" or ch > "9":
            return None
        idx += 1
    return int(token)


def parse_bounded(token: str, low: int, high: int) -> Optional[int]:
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_token(token: str, max_len: int) -> bool:
    if not token or len(token) > max_len:
        return False
    for ch in token:
        if ch not in IDENT_CHARS:
            return False
    return True


def valid_ident(token: str) -> bool:
    return valid_token(token, MAX_ID_LEN)


def normalize_field(token: str) -> Optional[str]:
    if token in FIELD_ALIASES:
        return FIELD_ALIASES[token]
    return None


def field_value(field: str, token: str) -> Optional[int]:
    bounds = FIELD_BOUNDS.get(field)
    if bounds is None:
        return None
    return parse_bounded(token, bounds[0], bounds[1])
