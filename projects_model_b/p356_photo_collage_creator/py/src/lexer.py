"""Lexical decoding helpers for the whitespace line protocol."""
import re

from domain import EngineError

_ID_RE = re.compile(r"[A-Za-z0-9_-]{1,16}\Z")
_UINT_RE = re.compile(r"[0-9]+\Z")
_FIELD_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")


def tokenize(raw):
    """Split a raw stdin line into whitespace-delimited tokens."""
    return raw.strip().split()


def decode_command(token):
    """Validate and return an upper-case command token."""
    if not token or not token.isalpha() or not token.isupper():
        raise EngineError("SYNTAX")
    return token


def decode_id(token):
    """Decode a bounded, case-sensitive entity identifier."""
    if not _ID_RE.fullmatch(token):
        raise EngineError("TYPE")
    return token


def decode_uint(token, label, maximum=1000000000):
    """Decode a plain base-10 unsigned integer within inclusive bounds."""
    if not _UINT_RE.fullmatch(token):
        raise EngineError("TYPE")
    value = int(token, 10)
    if value < 0 or value > maximum:
        raise EngineError("RANGE")
    return value


def decode_small_uint(token, label, maximum):
    """Decode an unsigned integer used for compact metadata fields."""
    value = decode_uint(token, label, maximum)
    if value > maximum:
        raise EngineError("RANGE")
    return value


def decode_field(token):
    """Decode an ADJUST field name without treating it as an identifier."""
    if not _FIELD_RE.fullmatch(token):
        raise EngineError("ARG")
    return token.lower()


def require_arity(tokens, count):
    """Enforce an exact token count for fixed-shape commands."""
    if len(tokens) != count:
        raise EngineError("SYNTAX")
    return tokens
