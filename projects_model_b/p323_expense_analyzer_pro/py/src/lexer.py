"""Tokenizing and typed decoding for the expense line protocol."""
import re

VERBS = ("REGISTER", "UPDATE", "REMOVE", "BUDGET", "ROLLBACK", "REPORT",
         "LEADERBOARD", "EXIT", "QUIT")
_CAT = re.compile(r"^[a-z][a-z0-9_]{0,15}$")


class TokenError(Exception):
    """Decoding failure carrying one protocol error code."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokenize(line):
    """Split one raw line into whitespace separated tokens."""
    return line.strip().split()


def parse_verb(tokens):
    """Return the upper-cased command verb of a token list."""
    verb = tokens[0].upper()
    if verb not in VERBS:
        raise TokenError("UNKNOWN_CMD")
    return verb


def decode_int(text, low, high, code):
    """Decode a canonical decimal integer inside an inclusive range."""
    if not text:
        raise TokenError(code)
    sign = 1
    body = text
    if text[0] in "+-":
        sign = -1 if text[0] == "-" else 1
        body = text[1:]
    if not body or not body.isdigit() or len(body) > 12:
        raise TokenError(code)
    value = sign * int(body)
    if value < low or value > high:
        raise TokenError(code)
    return value


def decode_category(text):
    """Validate a lowercase category label."""
    if not _CAT.match(text):
        raise TokenError("BAD_CATEGORY")
    return text


def decode_pair(token):
    """Split a key=value token into its two halves."""
    key, sep, value = token.partition("=")
    if not sep or not key:
        raise TokenError("ARG_SHAPE")
    return key, value


def expect_arity(tokens, count):
    """Enforce an exact token count for a command."""
    if len(tokens) != count:
        raise TokenError("ARG_COUNT")
