"""Strict token and argument decoding for the animation command language."""

import re

NAME_RE = re.compile(r"[a-z][a-z0-9_-]{0,31}$")
EASINGS = ("linear", "ease_in", "ease_out", "ease_in_out")
SORTS = ("frame", "value", "track")
ORDERS = ("asc", "desc")
METRICS = ("count", "span", "mean", "score")


class LexError(Exception):
    """A recoverable command error carrying a protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one already-trimmed input line into whitespace tokens."""
    return line.split()


def decode_args(tokens):
    """Decode key=value tokens, rejecting malformed or repeated keys."""
    args = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("ARG")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("ARG")
        if key in args:
            raise LexError("ARG")
        args[key] = value
    return args


def require_keys(args, allowed, required):
    """Validate argument vocabulary and mandatory keys."""
    for key in args:
        if key not in allowed:
            raise LexError("ARG")
    for key in required:
        if key not in args:
            raise LexError("MISSING")


def decode_int(text, low, high):
    """Decode a strict signed decimal integer and range-check it."""
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isascii() or not body.isdigit():
        raise LexError("RANGE")
    number = int(text)
    if number < low or number > high:
        raise LexError("RANGE")
    return number


def decode_name(text):
    """Decode a canonical lowercase animation track name."""
    if not NAME_RE.match(text):
        raise LexError("NAME")
    return text


def decode_enum(text, choices):
    """Decode one of a fixed set of lowercase symbolic values."""
    if text not in choices:
        raise LexError("ARG")
    return text
