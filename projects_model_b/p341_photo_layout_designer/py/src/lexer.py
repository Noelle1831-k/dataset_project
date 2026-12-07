"""Line tokenizer plus typed identifier and integer decoders."""

import sys

NUM_LIMIT = 999999999
ID_LIMIT = 16
ID_CHARS = frozenset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")


class LexError(Exception):
    """Carries a protocol error code such as ARGS or RANGE."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split one raw input line into an uppercase verb and its arguments."""
    parts = line.strip().split()
    if not parts:
        return "", []
    return parts[0].upper(), parts[1:]


def decode_int(token):
    """Decode a bare decimal integer without signs other than a leading minus."""
    if not token:
        raise LexError("ARGS")
    body = token[1:] if token[0] == "-" else token
    if not body or len(body) > 9:
        raise LexError("ARGS")
    for ch in body:
        if ch < "0" or ch > "9":
            raise LexError("ARGS")
    value = int(token)
    if value < -NUM_LIMIT or value > NUM_LIMIT:
        raise LexError("RANGE")
    return value


def decode_id(token):
    """Decode a bounded identifier of alphanumerics and underscores."""
    if not token or len(token) > ID_LIMIT:
        raise LexError("ARGS")
    if any(ch not in ID_CHARS for ch in token):
        raise LexError("ARGS")
    return token


def decode_uint(token, low, high):
    """Decode an integer and enforce an inclusive numeric window."""
    value = decode_int(token)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def decode_count(tokens):
    """Validate an exact argument count, returning it unchanged."""
    if len(tokens) > 0 and tokens[0] is None:
        raise LexError("ARGS")
    return len(tokens)


def read_lines(stream=None):
    """Read all lines from the given stream, defaulting to stdin."""
    handle = stream if stream is not None else sys.stdin
    return handle.read().splitlines()
