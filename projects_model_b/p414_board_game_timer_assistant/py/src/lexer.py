"""Tokenizer and scalar validation helpers for the timer CLI."""
import re

NAME_RE = re.compile(r"^[A-Za-z0-9_-]+$")


class LexError(Exception):
    """Carries a stable error code and a short detail token."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def clean_line(raw):
    """Strip a raw input line; return None for blanks and comments."""
    line = raw.strip()
    if not line or line.startswith("#"):
        return None
    return line


def tokenize(line):
    """Split a command line into an uppercase verb and key/value pairs."""
    parts = line.split()
    cmd = parts[0].upper()
    pairs = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX", "pair=" + token)
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or key in pairs or not value:
            raise LexError("SYNTAX", "key=" + key)
        pairs[key] = value
    return cmd, pairs


def check_keys(pairs, allowed, required):
    """Reject unknown keys and report the first missing required key."""
    for key in pairs:
        if key not in allowed:
            raise LexError("SYNTAX", "key=" + key)
    for key in required:
        if key not in pairs:
            raise LexError("ARG", "missing=" + key)


def parse_int(pairs, key, low, high):
    """Parse a strict ASCII non-negative integer within an inclusive range."""
    text = pairs[key]
    if not text.isascii() or not text.isdigit():
        raise LexError("ARG", "int=" + key)
    value = int(text)
    if value < low or value > high:
        raise LexError("ARG", "range=" + key)
    return value


def parse_name(pairs, key, limit):
    """Validate a short ASCII identifier and normalize it to lowercase."""
    text = pairs[key]
    if len(text) > limit or not NAME_RE.fullmatch(text):
        raise LexError("ARG", "name=" + key)
    return text.lower()
