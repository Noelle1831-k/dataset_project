"""Tokenizer and typed decoders for the sanctuary line protocol."""

import re

ID_PATTERN = re.compile(r"^[a-z][a-z0-9_]{0,11}$")
INT_PATTERN = re.compile(r"^[0-9]+$")


class LexError(Exception):
    """Raised when a request line cannot be decoded into a valid command."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line into an upper-case command plus raw key/value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, []
    command = parts[0].upper()
    pairs = []
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not key or not value:
            raise LexError("SYNTAX")
        pairs.append((key, value))
    return command, pairs


def decode_args(pairs, allowed):
    """Validate keys against an allow-list and collapse them into a dict."""
    decoded = {}
    for key, value in pairs:
        if key not in allowed:
            raise LexError("SYNTAX")
        if key in decoded:
            raise LexError("SYNTAX")
        decoded[key] = value
    return decoded


def decode_int(text, low, high):
    """Decode a bounded non-negative integer or raise a typed argument error."""
    if not INT_PATTERN.match(text):
        raise LexError("ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def decode_id(text):
    """Decode a resident identifier and enforce the canonical lower-case shape."""
    if not ID_PATTERN.match(text):
        raise LexError("ARG")
    return text


def decode_choice(text, choices):
    """Decode one token from a fixed set of domain keywords."""
    if text not in choices:
        raise LexError("ARG")
    return text


def require(args, keys):
    """Ensure every mandatory key of a command was supplied."""
    for key in keys:
        if key not in args:
            raise LexError("SYNTAX")
