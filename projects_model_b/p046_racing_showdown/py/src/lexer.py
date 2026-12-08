"""Whitespace line tokenizer and typed argument decoders for the racing CLI."""
import re
from dataclasses import dataclass

NAME_RE = re.compile(r"^[A-Za-z0-9_]+$")
INT_RE = re.compile(r"^-?[0-9]+$")
MAX_ARGS = 8
MAX_TOKEN = 64
MAX_NAME = 31


@dataclass
class LexLine:
    """One decoded command line: command token plus ordered key/value pairs."""
    command: str
    pairs: dict


def parse_line(raw):
    """Tokenize a non-blank line, returning ``(LexLine, None)`` or ``(None, code)``."""
    parts = raw.strip().split()
    if not parts:
        return None, "SYNTAX"
    command = parts[0].upper()
    if not NAME_RE.match(command) or len(command) > MAX_TOKEN:
        return None, "SYNTAX"
    pairs = {}
    for token in parts[1:]:
        if token.count("=") != 1 or len(token) > MAX_TOKEN:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not NAME_RE.match(key) or not value or key in pairs:
            return None, "SYNTAX"
        pairs[key] = value
    if len(pairs) > MAX_ARGS:
        return None, "SYNTAX"
    return LexLine(command, pairs), None


def check_keys(line, allowed):
    """Reject unknown keys and report whether every key is recognized."""
    for key in line.pairs:
        if key not in allowed:
            return "SYNTAX"
    return None


def get_name(line, key, required=True):
    """Read a bounded identifier; missing is SYNTAX and malformed is RANGE."""
    if key not in line.pairs:
        return (None, "SYNTAX") if required else ("", None)
    value = line.pairs[key]
    if len(value) > MAX_NAME or not NAME_RE.match(value):
        return None, "RANGE"
    return value, None


def get_int(line, key, low, high, required=True):
    """Read a bounded base-10 integer without float or locale conversion."""
    if key not in line.pairs:
        if required:
            return None, "SYNTAX"
        return 0, None
    text = line.pairs[key]
    if not INT_RE.match(text) or len(text) > 18:
        return None, "RANGE"
    value = int(text, 10)
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def get_choice(line, key, choices, required=True):
    """Read a case-insensitive enum value from a fixed vocabulary."""
    if key not in line.pairs:
        return (None, "SYNTAX") if required else ("", None)
    value = line.pairs[key].upper()
    for choice in choices:
        if value == choice.upper():
            return choice, None
    return None, "RANGE"
