"""Strict line tokenization and typed numeric decoding."""
import re

ID_PATTERN = re.compile(r"^[a-z0-9_]{1,16}$")
NAME_PATTERN = re.compile(r"^[A-Za-z0-9_-]{1,24}$")


def tokenize(line):
    """Split a command line into non-empty whitespace tokens."""
    return [part for part in line.strip().split() if part]


def decode_args(tokens):
    """Decode key=value tokens, rejecting missing, empty or duplicate keys."""
    args = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            return None
        args[key] = value
    return args


def parse_int(text, low, high):
    """Parse a base-10 integer inside inclusive bounds."""
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text) or not text[start:].isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_decimal10(text, low, high):
    """Parse a decimal with at most one fractional digit into tenths."""
    if not text:
        return None
    sign = 1
    body = text
    if body[0] in "+-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    pieces = body.split(".")
    if len(pieces) > 2 or not pieces[0] or not pieces[0].isdigit():
        return None
    fraction = pieces[1] if len(pieces) == 2 else ""
    if len(fraction) > 1 or (len(pieces) == 2 and not fraction.isdigit()):
        return None
    tenths = int(pieces[0]) * 10 + (int(fraction) if fraction else 0)
    value = sign * tenths
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    """Return true for a canonical lowercase member identifier."""
    return bool(text and ID_PATTERN.match(text))


def valid_name(text):
    """Return true for a compact display-name token."""
    return bool(text and NAME_PATTERN.match(text))


def exact_keys(args, required, optional=()):
    """Validate argument names and return True when the key set is legal."""
    if args is None or not set(required).issubset(args):
        return False
    return set(args).issubset(set(required) | set(optional))
