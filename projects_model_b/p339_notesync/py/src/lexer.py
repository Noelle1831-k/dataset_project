"""Token and typed-field decoding for the NoteSync+ line protocol."""
import re

MAX_WORDS = 10 ** 9
MAX_IDENT = 32
MAX_TOP = 100
_IDENT = re.compile(r"^[A-Za-z0-9_.-]+$")
_INT = re.compile(r"^-?[0-9]+$")


class Fail(Exception):
    """A recoverable protocol failure carrying a canonical error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(raw):
    """Return upper-cased command and argument tokens, or None for a blank line."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def parse_identifier(text, code="ARG"):
    """Validate one identifier and return it unchanged."""
    if not isinstance(text, str) or len(text) > MAX_IDENT or not _IDENT.match(text):
        raise Fail(code)
    return text


def parse_integer(text, low, high, code="TYPE"):
    """Parse a decimal signed integer inside an inclusive range."""
    if not _INT.match(text):
        raise Fail(code)
    try:
        value = int(text, 10)
    except ValueError:
        raise Fail(code)
    if value < low or value > high:
        raise Fail("RANGE")
    return value


def parse_options(tokens, allowed):
    """Parse key=value options, rejecting malformed, unknown or duplicate keys."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise Fail("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if key not in allowed or not value or key in fields:
            raise Fail("SYNTAX")
        fields[key] = value
    return fields


def parse_exact(tokens, count, minimum=False):
    """Enforce an argument arity, optionally allowing a variable tail."""
    if (minimum and len(tokens) < count) or (not minimum and len(tokens) != count):
        raise Fail("ARG")
    return tokens
