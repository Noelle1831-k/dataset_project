"""Line tokenizer and typed decoders for the dependency analyzer."""
import re

MODULE_RE = re.compile(r"^[A-Za-z0-9_.:-]{1,32}$")
IDINT_RE = re.compile(r"^[0-9]{1,7}$")
SIGNED_RE = re.compile(r"^[+-]?[0-9]{1,7}$")
MAX_LOC = 1000000


def split_line(raw):
    """Split a raw input line into whitespace-separated tokens."""
    return [t for t in raw.strip().split() if t]


class TokenError(Exception):
    """Raised when a token fails a syntax or bounds check."""


def decode_module(tok):
    """Validate and return a module identifier token."""
    if tok is None or not MODULE_RE.match(tok):
        raise TokenError("BAD_NAME")
    return tok


def decode_count(tok, lo, hi):
    """Validate and return a bounded non-negative integer token."""
    if tok is None or not IDINT_RE.match(tok):
        raise TokenError("BAD_INT")
    value = int(tok)
    if value < lo or value > hi:
        raise TokenError("OUT_OF_RANGE")
    return value


def decode_signed(tok, lo, hi):
    """Validate and return a bounded signed integer token."""
    if tok is None or not SIGNED_RE.match(tok):
        raise TokenError("BAD_INT")
    value = int(tok)
    if value < lo or value > hi:
        raise TokenError("OUT_OF_RANGE")
    return value


def decode_optional_count(tokens, index, default, lo, hi):
    """Decode an optional trailing count argument, else fall back."""
    if index >= len(tokens):
        return default
    return decode_count(tokens[index], lo, hi)


def expect_arity(tokens, exact):
    """Enforce an exact argument count (command word included)."""
    if len(tokens) != exact:
        raise TokenError("BAD_ARITY")
    return True


def expect_range_arity(tokens, lo, hi):
    """Enforce an inclusive argument-count range."""
    if len(tokens) < lo or len(tokens) > hi:
        raise TokenError("BAD_ARITY")
    return True


def canonical_command(tok):
    """Uppercase a command token and reject non-alphabetic spells."""
    if tok is None or not tok.isalpha():
        raise TokenError("BAD_CMD")
    return tok.upper()


def split_csv(text):
    """Split a comma separated list, dropping empty fragments."""
    return [part for part in text.split(",") if part]
