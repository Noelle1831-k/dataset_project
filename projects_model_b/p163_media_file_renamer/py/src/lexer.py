"""Line lexer and typed token decoders for the rename protocol."""
KINDS = ("audio", "image", "video")
MAX_SIZE = 1000000000


def tokenize(line):
    """Split a non-blank protocol line on ASCII whitespace."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_fields(tokens):
    """Decode key=value tokens into a field dictionary."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "SYNTAX"
        key, value = token.split("=")
        if not key or not value:
            return None, "SYNTAX"
        if key in fields:
            return None, "ARG"
        fields[key] = value
    return fields, None


def parse_int(raw, low, high):
    """Parse a signed decimal integer and enforce inclusive bounds."""
    if not raw:
        return None, "NUM"
    negative = raw[0] == "-"
    digits = raw[1:] if negative else raw
    if not digits or len(digits) > 12 or not digits.isdigit():
        return None, "NUM"
    value = int(digits)
    if negative:
        value = -value
    if value < low or value > high:
        return None, "NUM"
    return value, None


def parse_enum(raw, allowed):
    """Return a canonical allowed token or an ERR VALUE code."""
    if raw not in allowed:
        return None, "VALUE"
    return raw, None


def chars_ok(raw, allowed):
    """Check a label against a fixed ASCII character set."""
    for char in raw:
        if char not in allowed:
            return False
    return True


def parse_id(raw):
    """Validate a compact lowercase entity identifier."""
    if not raw or len(raw) > 16 or not chars_ok(raw, "abcdefghijklmnopqrstuvwxyz0123456789_"):
        return None, "VALUE"
    return raw, None


def parse_folder(raw):
    """Validate a folder label, rejecting the selector wildcard."""
    if not raw or len(raw) > 30 or raw == "all":
        return None, "VALUE"
    if not chars_ok(raw, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-"):
        return None, "VALUE"
    return raw, None


def parse_size(raw):
    """Decode a non-negative byte count."""
    return parse_int(raw, 0, MAX_SIZE)
