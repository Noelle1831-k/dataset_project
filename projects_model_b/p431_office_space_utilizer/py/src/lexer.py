"""Input tokenization and strict scalar decoding."""
import re

_IDENT_RE = re.compile(r"^[A-Za-z0-9_-]+$")
_INT_RE = re.compile(r"^[-+]?[0-9]+$")
MAX_IDENT = 32


class LexError(ValueError):
    """A syntax or scalar validation failure carrying a protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a protocol line on whitespace."""
    return line.strip().split()


def valid_identifier(value):
    """Accept short ASCII identifiers used for ids and zones."""
    return 0 < len(value) <= MAX_IDENT and _IDENT_RE.match(value) is not None


def parse_int(token, low=None, high=None):
    """Decode a strict decimal integer, enforcing optional inclusive bounds."""
    if _INT_RE.match(token) is None:
        raise LexError("BAD_INT")
    value = int(token)
    if low is not None and value < low:
        raise LexError("BAD_INT")
    if high is not None and value > high:
        raise LexError("BAD_INT")
    return value


def parse_key_values(tokens):
    """Parse unique key=value assignments; bare tokens are syntax errors."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("BAD_FIELD")
        fields[key] = value
    return fields


def ensure_arity(args, minimum, maximum):
    """Guard command arity with a canonical syntax error."""
    if len(args) < minimum or len(args) > maximum:
        raise LexError("SYNTAX")
