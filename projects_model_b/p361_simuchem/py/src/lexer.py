"""Token decoding, ASCII numeric checks and protocol validation."""

ID_MAX = 24


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _ascii_alnum(ch):
    return ("0" <= ch <= "9") or ("A" <= ch <= "Z") or ("a" <= ch <= "z")


def _valid_id(text):
    if not text or len(text) > ID_MAX or not _ascii_alnum(text[0]):
        return False
    for ch in text:
        if not (_ascii_alnum(ch) or ch == "_"):
            return False
    return True


def tokenize(line):
    """Split a line into an uppercase command and a lowercase key map."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    fields = {}
    for raw in parts[1:]:
        if "=" not in raw:
            raise LexError("SYNTAX")
        key, value = raw.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key.lower()] = value
    return parts[0].upper(), fields


def parse_int(fields, key, low, high, default=None):
    """Decode a bounded base-10 integer using ASCII-only digits."""
    if key not in fields:
        if default is not None:
            return default
        raise LexError("ARG")
    text = fields[key]
    digits = text[1:] if text[:1] == "-" else text
    if not digits or (text[:1] not in ("-", "") and not ("0" <= text[:1] <= "9")):
        raise LexError("SYNTAX")
    for ch in digits:
        if not ("0" <= ch <= "9"):
            raise LexError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_id(fields):
    """Decode and validate an entity identifier."""
    text = fields.get("id")
    if text is None:
        raise LexError("ARG")
    if not _valid_id(text):
        raise LexError("SYNTAX")
    return text


def require_keys(fields, allowed):
    """Reject unknown arguments while tolerating the expected subset."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")


def choose_mode(fields, allowed):
    """Decode one required mode token from a fixed set."""
    mode = fields.get("mode")
    if mode is None:
        raise LexError("ARG")
    if mode not in allowed:
        raise LexError("ARG")
    return mode
