"""Strict whitespace tokenizer and typed decoders for the racing CLI."""
from dataclasses import dataclass

MAX_TOKENS = 12


@dataclass
class CommandLine:
    """A parsed verb plus its key=value argument map."""
    verb: str
    args: dict
    raw: str


def parse_line(line):
    """Return (CommandLine|None, error_code|None); blank lines yield (None, None)."""
    text = line.strip()
    if not text:
        return None, None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        return None, "SYNTAX"
    verb = parts[0].upper()
    if not verb.isalpha():
        return None, "SYNTAX"
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            return None, "SYNTAX"
        args[key] = value
    return CommandLine(verb, args, text), None


def parse_int(value, low, high):
    """Decode a bounded decimal integer, rejecting signs, spaces, and overflow text."""
    if value is None or not value.isdigit():
        return None
    if len(value) > 9:
        return None
    number = int(value)
    if number < low or number > high:
        return None
    return number


def parse_choice(value, allowed):
    """Uppercase and validate a symbolic token against an explicit allow-list."""
    if value is None:
        return None
    token = value.upper()
    if token not in allowed:
        return None
    return token


def valid_id(value):
    """Return a canonical uppercase racer id or None when syntax/bounds fail."""
    if value is None or not 1 <= len(value) <= 12 or not value.isalnum():
        return None
    return value.upper()


def require_keys(args, required, optional=()):
    """Check that all required keys and no undeclared keys are present."""
    keys = set(args)
    if not set(required) <= keys:
        return False
    return keys <= (set(required) | set(optional))
