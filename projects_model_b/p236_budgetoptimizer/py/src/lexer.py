"""Line tokenizer plus typed token decoders for the BudgetOptimizer CLI."""

import re

MAX_MONEY = 100_000_000_00
NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,20}$")
INT_RE = re.compile(r"^[+-]?[0-9]{1,12}$")


class LexError(Exception):
    """Raised when a token cannot be decoded into a domain value."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text, low, high):
    """Decode a bounded integer token or raise a coded LexError."""
    if not INT_RE.match(text):
        raise LexError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_name(text):
    """Validate a category identifier and return it unchanged."""
    if not NAME_RE.match(text):
        raise LexError("SYNTAX")
    return text


def parse_keyword(text, allowed):
    """Decode one of a fixed set of lowercase keywords."""
    key = text.lower()
    if key not in allowed:
        raise LexError("ARG")
    return key


def split_options(tokens, allowed):
    """Decode ``key=value`` tokens, rejecting duplicates and unknown keys."""
    opts = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, _, raw = token.partition("=")
        key = key.lower()
        if key not in allowed or raw == "":
            raise LexError("ARG")
        if key in opts:
            raise LexError("DUP")
        opts[key] = raw
    return opts


def decode(line):
    """Turn one raw line into a verb and its raw argument tokens."""
    argv = tokenize(line)
    if not argv:
        raise LexError("EMPTY")
    return {"verb": argv[0].upper(), "args": argv[1:]}
