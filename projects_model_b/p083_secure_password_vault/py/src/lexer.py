"""Line tokenizer and scalar validators for the vault protocol."""

ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-"
VAULT_CHARS = ID_CHARS
MAX_ID = 32
MAX_VAULT = 24
MAX_SERVICE = 48
MAX_SECRET = 64


class LexError(Exception):
    """A deterministic protocol error carrying only a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _printable(value):
    return len(value) > 0 and all(33 <= ord(ch) <= 126 for ch in value)


def valid_id(value):
    return 1 <= len(value) <= MAX_ID and all(ch in ID_CHARS for ch in value)


def valid_vault(value):
    return 1 <= len(value) <= MAX_VAULT and all(ch in VAULT_CHARS for ch in value)


def valid_service(value):
    return 1 <= len(value) <= MAX_SERVICE and _printable(value) and "=" not in value


def valid_secret(value):
    return 1 <= len(value) <= MAX_SECRET and _printable(value)


def parse_int(text, low, high):
    """Parse a canonical decimal integer and enforce inclusive bounds."""
    if text is None or text == "":
        raise LexError("ARG")
    body = text[1:] if text[0] == "-" else text
    if body == "" or not body.isdigit():
        raise LexError("ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def tokenize(line):
    """Return (uppercase command, ordered argument dictionary)."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if key == "" or value == "" or not key.replace("_", "a").isalnum():
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args
