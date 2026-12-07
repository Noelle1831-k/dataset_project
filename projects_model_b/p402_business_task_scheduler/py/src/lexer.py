"""Token decoding and strict scalar validation for scheduler command lines."""

from dataclasses import dataclass

MAX_LINE = 240
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
COMMANDS = ("REGISTER", "UPDATE", "ASSIGN", "PROGRESS", "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT")
STATUSES = ("PENDING", "ACTIVE", "DONE")


@dataclass(frozen=True)
class Token:
    key: str
    raw: str


@dataclass(frozen=True)
class Lexed:
    command: str
    tokens: tuple
    error: str


def _valid_word(value, limit):
    if not value or len(value) > limit:
        return False
    for ch in value:
        if ch not in ID_CHARS:
            return False
    return True


def decode_line(line):
    """Return a Lexed command, rejecting odd whitespace and duplicate keys."""
    text = line.strip()
    if not text:
        return Lexed("", (), "EMPTY_LINE")
    if len(text) > MAX_LINE:
        return Lexed("", (), "SYNTAX")
    parts = text.split()
    command = parts[0]
    if command not in COMMANDS:
        return Lexed("", (), "SYNTAX")
    seen = set()
    tokens = []
    for part in parts[1:]:
        if part.count("=") != 1:
            return Lexed("", (), "ARG")
        key, raw = part.split("=", 1)
        if not key or key in seen:
            return Lexed("", (), "ARG")
        seen.add(key)
        tokens.append(Token(key, raw))
    return Lexed(command, tuple(tokens), "")


def token_map(tokens):
    """Convert tokens into a dictionary without hiding duplicate mistakes."""
    result = {}
    for token in tokens:
        result[token.key] = token.raw
    return result


def parse_int(raw, low, high):
    """Parse a canonical decimal integer in the inclusive bounded range."""
    if not raw:
        return None
    digits = raw[1:] if raw[0] in "+-" else raw
    if not digits or not digits.isdigit():
        return None
    if len(digits) > 9:
        return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def parse_id(raw, limit=16):
    """Validate a compact task identifier."""
    return raw if _valid_word(raw, limit) else None


def parse_owner(raw):
    """Validate a compact team-member name."""
    return raw if _valid_word(raw, 12) else None


def parse_status(raw):
    """Return a canonical derived status or None."""
    return raw if raw in STATUSES else None


def require_keys(values, required, allowed):
    """Check required and unknown keys, returning an error code or empty string."""
    for key in required:
        if key not in values:
            return "ARG"
    for key in values:
        if key not in allowed:
            return "ARG"
    return ""
