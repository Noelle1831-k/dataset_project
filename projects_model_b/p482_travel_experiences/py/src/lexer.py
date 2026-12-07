"""Line lexer: whitespace tokenization, key=value decoding and scalar validation."""

MAX_FIELDS = 24
MAX_KEY = 24
MAX_VALUE = 64
DIGITS = "0123456789"
ID_ALPHABET = "abcdefghijklmnopqrstuvwxyz0123456789_-"
WORD_ALPHABET = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class LexError(Exception):
    """Syntax or scalar validation failure carrying its protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line into an upper-case command and raw key/value pairs."""
    parts = line.split()
    if not parts:
        raise LexError("SYNTAX")
    if len(parts) > MAX_FIELDS + 1:
        raise LexError("SYNTAX")
    command = parts[0]
    if not command.isalpha() or len(command) > 16:
        raise LexError("UNKNOWN_CMD")
    fields = []
    for part in parts[1:]:
        if part.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = part.split("=")
        if not key or not value or len(key) > MAX_KEY or len(value) > MAX_VALUE:
            raise LexError("SYNTAX")
        fields.append((key.lower(), value))
    return command.upper(), fields


def field_map(fields):
    """Fold key/value pairs into a dict, rejecting repeated keys."""
    out = {}
    for key, value in fields:
        if key in out:
            raise LexError("DUP_KEY")
        out[key] = value
    return out


def parse_int(text):
    """Decode an optional-sign base-10 integer, rejecting anything non-numeric."""
    body = text[1:] if text[:1] in ("-", "+") else text
    if not body or any(ch not in DIGITS for ch in body):
        raise LexError("TYPE")
    if len(body) > 12:
        raise LexError("RANGE")
    return int(text)


def parse_range(text, lo, hi):
    """Decode an integer and enforce an inclusive numeric window."""
    value = parse_int(text)
    if value < lo or value > hi:
        raise LexError("RANGE")
    return value


def parse_word(text, lo_len, hi_len, alphabet, code):
    """Validate a short canonical token against a length window and alphabet."""
    if not text or len(text) < lo_len or len(text) > hi_len:
        raise LexError(code)
    for ch in text:
        if ch not in alphabet:
            raise LexError(code)
    return text


def parse_choice(text, choices, code):
    """Normalize a token to lower case and require membership in a fixed set."""
    lowered = text.lower()
    if lowered not in choices:
        raise LexError(code)
    return lowered
