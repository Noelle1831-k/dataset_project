"""Line tokenizer and typed decoders for the practice-scheduler CLI."""
import re

_TOKEN_RE = re.compile(r"^\S+$")
_IDENT_RE = re.compile(r"^[a-z][a-z0-9_]{1,11}$")


class LexError(Exception):
    """Syntax or bounds failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Split a raw input line into whitespace-separated tokens."""
    return line.strip().split()


def require_arity(tokens, expected, code="ARGS"):
    """Guard token count so routers can trust positional access."""
    if len(tokens) != expected:
        raise LexError(code)
    return tokens


def decode_int(token, low, high, code="RANGE"):
    """Strict base-10 integer decode with inclusive bounds."""
    text = token.strip()
    if not text or not _TOKEN_RE.match(text):
        raise LexError("BAD_INT")
    sign = 1
    body = text
    if body[0] in "+-":
        sign = -1 if body[0] == "-" else 1
        body = body[1:]
    if not body or not body.isdigit():
        raise LexError("BAD_INT")
    value = sign * int(body)
    if value < low or value > high:
        raise LexError(code)
    return value


def decode_ident(token):
    """Validate lowercase language/domain identifiers."""
    if not _IDENT_RE.match(token):
        raise LexError("BAD_TOKEN")
    return token


def decode_skill(token, allowed):
    """Decode a skill token against the explicit domain allow-list."""
    if token not in allowed:
        raise LexError("BAD_SKILL")
    return token


def decode_command(token):
    """Reject non-uppercase command words before dispatch."""
    if not token.isalpha() or not token.isupper():
        raise LexError("BAD_CMD")
    return token
