"""Tokenization and strict scalar decoders for the NoteConnect protocol."""


class LexError(Exception):
    """A protocol error carrying a stable machine-readable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-blank command line into tokens and enforce arity bounds."""
    tokens = line.strip().split()
    if not tokens or len(tokens) > 8:
        raise LexError("SYNTAX")
    for token in tokens:
        if len(token) > 32:
            raise LexError("BAD_ARG")
    return tokens


def valid_name(token, limit=32):
    """Return True for an ASCII identifier/tag/title token."""
    if len(token) < 1 or len(token) > limit:
        return False
    for char in token:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            return False
    return True


def parse_uint(token, low, high):
    """Decode an unsigned decimal token within inclusive bounds."""
    if not token.isdigit():
        raise LexError("BAD_ARG")
    value = int(token, 10)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def require_arity(tokens, expected):
    """Require an exact token count."""
    if len(tokens) != expected:
        raise LexError("SYNTAX")


def command_name(tokens):
    """Return the canonical upper-case command word."""
    return tokens[0].upper()
