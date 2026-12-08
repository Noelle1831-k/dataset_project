"""Line tokenization and strict scalar decoding."""


class LexError(Exception):
    """Carries a stable protocol error code and optional key."""

    def __init__(self, code, key=None):
        super().__init__(code)
        self.code = code
        self.key = key


def _ascii_word(text):
    return len(text) > 0 and all(("a" <= c <= "z") or ("0" <= c <= "9") or c == "_" for c in text)


def _ascii_command(text):
    return len(text) > 0 and all("A" <= c <= "Z" for c in text)


def integer_text(raw):
    """Accept only a small base-10 integer with an optional minus sign."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or len(body) > 12 or not body.isascii() or not body.isdecimal():
        return False
    return all("0" <= c <= "9" for c in body)


def parse_line(raw):
    """Return (COMMAND, args) or None for an ignorable blank line."""
    text = raw.strip()
    if not text:
        return None
    fields = text.split()
    command = fields[0].upper()
    if not _ascii_command(command):
        raise LexError("SYNTAX")
    args = {}
    for field in fields[1:]:
        if "=" not in field:
            raise LexError("SYNTAX")
        key, value = field.split("=", 1)
        key = key.lower()
        if not _ascii_word(key) or not value:
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("DUP_KEY", key)
        args[key] = value
    return command, args


def ensure_allowed(args, allowed):
    for key in args:
        if key not in allowed:
            raise LexError("UNKNOWN_KEY", key)


def ensure_required(args, required):
    for key in required:
        if key not in args:
            raise LexError("MISSING", key)


def decode_int(args, key, required=False, default=0):
    if key not in args:
        if required:
            raise LexError("MISSING", key)
        return default
    raw = args[key]
    if not integer_text(raw):
        raise LexError("BAD_TYPE", key)
    return int(raw)
