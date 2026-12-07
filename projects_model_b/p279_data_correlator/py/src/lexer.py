"""Tokenization and strict scalar decoding for the line protocol."""


class LexError(Exception):
    """A recoverable command syntax or argument error."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code


def _ascii_letter(ch):
    """Return True for an ASCII alphabetic character."""
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def _ascii_digit(ch):
    """Return True for an ASCII decimal digit."""
    return "0" <= ch <= "9"


def tokenize(line):
    """Split a physical line into an upper-case verb and key/value map."""
    parts = line.strip().split()
    if not parts:
        return "", {}
    command = parts[0].upper()
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise LexError("SYNTAX", "argument must be key=value")
        key, value = part.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX", "empty key or value")
        if not all(_ascii_letter(ch) for ch in key):
            raise LexError("KEY", "invalid key")
        key = key.lower()
        if key in args:
            raise LexError("KEY", "duplicate key")
        args[key] = value
    return command, args


def decode_int(text, low, high):
    """Decode a bounded decimal integer without accepting float syntax."""
    if not text:
        raise LexError("VALUE", "empty integer")
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        raise LexError("VALUE", "missing digits")
    for ch in text[start:]:
        if not _ascii_digit(ch):
            raise LexError("VALUE", "non-decimal integer")
    value = int(text)
    if value < low or value > high:
        raise LexError("VALUE", "integer out of range")
    return value


def decode_id(text):
    """Normalize and validate a series id."""
    ident = text.lower()
    if len(ident) < 1 or len(ident) > 24:
        raise LexError("ID", "id length")
    for ch in ident:
        if not (_ascii_letter(ch) or _ascii_digit(ch) or ch in "_-"):
            raise LexError("ID", "id character")
    return ident


def decode_name(text):
    """Validate a display name while preserving letter case."""
    if len(text) < 1 or len(text) > 24:
        raise LexError("NAME", "name length")
    for ch in text:
        if not (_ascii_letter(ch) or _ascii_digit(ch) or ch in "_-."):
            raise LexError("NAME", "name character")
    return text


def decode_group(text):
    """Decode one of the three dataset groups."""
    group = text.upper()
    if group not in ("X", "Y", "Z"):
        raise LexError("GROUP", "unknown group")
    return group


def decode_method(text):
    """Decode a supported correlation method."""
    method = text.lower()
    if method not in ("pearson", "spearman"):
        raise LexError("METHOD", "unknown method")
    return method


def optional_int(args, key, default, low, high):
    """Return a bounded optional integer argument."""
    if key not in args:
        return default
    return decode_int(args[key], low, high)


def require(args, key):
    """Fetch a required raw argument or raise a value error."""
    if key not in args:
        raise LexError("VALUE", "missing " + key)
    return args[key]


def reject_unknown(args, allowed):
    """Reject any argument outside a command's accepted key set."""
    for key in args:
        if key not in allowed:
            raise LexError("ARG", "unknown argument " + key)
