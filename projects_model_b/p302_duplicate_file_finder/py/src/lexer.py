"""Line-oriented tokenizer and strict scalar validators."""

COMMANDS = ("INDEX", "UPDATE", "REMOVE", "REPORT", "FILTER", "ROLLBACK", "EXIT", "QUIT")
DIGITS = "0123456789"
HEX = "0123456789abcdef"
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")
PATH_CHARS = NAME_CHARS | {"/"}
KEY_CHARS = set("abcdefghijklmnopqrstuvwxyz_")


class TokenError(Exception):
    """A protocol failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def check_text(raw, allowed, lo, hi, code="ERR ARG"):
    """Validate length and an ASCII character set."""
    if raw is None or len(raw) < lo or len(raw) > hi:
        raise TokenError(code)
    for ch in raw:
        if ch not in allowed:
            raise TokenError(code)
    return raw


def valid_id(raw):
    """Return a validated identifier."""
    return check_text(raw, ID_CHARS, 1, 16)


def valid_name(raw):
    """Return a validated base name."""
    return check_text(raw, NAME_CHARS, 1, 32)


def valid_path(raw):
    """Return a validated absolute-looking path token."""
    if not raw.startswith("/") or "//" in raw:
        raise TokenError("ERR ARG")
    return check_text(raw, PATH_CHARS, 1, 80)


def valid_hash(raw):
    """Return a validated eight-character lower-case hash."""
    if raw is None or len(raw) != 8:
        raise TokenError("ERR ARG")
    for ch in raw:
        if ch not in HEX:
            raise TokenError("ERR ARG")
    return raw


def parse_uint(raw, lo, hi):
    """Parse a base-ten non-negative integer without sign or spaces."""
    if raw is None or raw == "":
        raise TokenError("ERR ARG")
    for ch in raw:
        if ch not in DIGITS:
            raise TokenError("ERR ARG")
    value = int(raw)
    if value < lo or value > hi:
        raise TokenError("ERR RANGE")
    return value


def parse_line(line):
    """Split one input line into a command and a field dictionary."""
    parts = line.split()
    if not parts:
        raise TokenError("ERR EMPTY")
    command = parts[0].upper()
    if command not in COMMANDS:
        raise TokenError("ERR SYNTAX")
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            raise TokenError("ERR SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or any(ch not in KEY_CHARS for ch in key.lower()):
            raise TokenError("ERR SYNTAX")
        key = key.lower()
        if key in fields:
            raise TokenError("ERR SYNTAX")
        fields[key] = value
    return command, fields


def require_only(fields, allowed):
    """Reject fields outside a command's accepted vocabulary."""
    for key in fields:
        if key not in allowed:
            raise TokenError("ERR ARG")
    return fields
