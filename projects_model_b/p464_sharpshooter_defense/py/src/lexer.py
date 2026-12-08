"""Tokenizer and strict scalar decoders for the defense line protocol."""
import re

_ID_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$")
_INT_RE = re.compile(r"^[+-]?[0-9]+$")
_RIFLES = ("M24", "AWM", "BARRETT")


def split_tokens(line):
    """Split a raw protocol line into whitespace-free tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text, low, high):
    """Decode one bounded base-10 integer without floating point."""
    if not _INT_RE.fullmatch(text):
        return False, 0, "BAD_ARG"
    if text[0] in "+-":
        digits = text[1:]
    else:
        digits = text
    if not digits:
        return False, 0, "BAD_ARG"
    value = int(text, 10)
    if value < low or value > high:
        return False, 0, "BAD_ARG"
    return True, value, ""


def parse_id(text):
    """Validate a player/entity identifier and preserve its spelling."""
    if not _ID_RE.fullmatch(text):
        return False, "", "BAD_ID"
    return True, text, ""


def parse_rifle(text):
    """Decode one of the three supported sniper rifle codes."""
    if text not in _RIFLES:
        return False, "", "BAD_RIFLE"
    return True, text, ""


def expect_arity(tokens, count):
    """Return true when a command has exactly the expected token count."""
    return len(tokens) == count
