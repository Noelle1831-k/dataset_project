"""Line tokenizer and strict scalar decoders for the arena protocol."""
import re

INT_RE = re.compile(r"^-?[0-9]+$")
IDENT_RE = re.compile(r"^[A-Za-z0-9_]{1,12}$")
MAX_TOKENS = 12


def strip_line(line):
    """Remove comments and surrounding whitespace."""
    return line.split("#", 1)[0].strip()


def tokenize(line):
    """Return (command, token_dict, error) for one protocol line."""
    clean = strip_line(line)
    if not clean:
        return None, None, None
    parts = clean.split()
    if len(parts) > MAX_TOKENS:
        return None, None, "SYNTAX"
    command = parts[0].upper()
    tokens = {}
    for part in parts[1:]:
        if "=" not in part:
            return command, None, "SYNTAX"
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or value == "":
            return command, None, "SYNTAX"
        if key in tokens:
            return command, None, "BAD_ARG"
        tokens[key] = value
    return command, tokens, None


def parse_int(text, low, high):
    """Parse a bounded base-10 integer, rejecting signs or floats."""
    if not INT_RE.match(text):
        return None, "BAD_ARG"
    value = int(text)
    if value < low or value > high:
        return None, "BAD_ARG"
    return value, None


def parse_ident(text):
    """Validate the short alphanumeric identifier grammar."""
    if not IDENT_RE.match(text):
        return None, "BAD_ARG"
    return text, None


def parse_choice(text, allowed):
    """Match one of the exact lowercase domain words."""
    if text not in allowed:
        return None, "BAD_ARG"
    return text, None


def check_keys(tokens, required, optional=()):
    """Enforce required keys and reject unknown extras."""
    allowed = set(required) | set(optional)
    if set(required) - set(tokens):
        return "BAD_ARG"
    if set(tokens) - allowed:
        return "BAD_ARG"
    return None
