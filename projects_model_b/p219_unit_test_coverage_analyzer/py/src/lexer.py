"""Tokenization and primitive decoding for the coverage line protocol."""

MAX_TOKEN_LEN = 220
MAX_ID_LEN = 64
INT64_MAX = 9223372036854775807


def split_tokens(line):
    """Split a command line on whitespace, preserving token order."""
    return line.strip().split()


def is_ident(token):
    """Accept compact IDs made of ASCII letters, digits, underscore and dash."""
    if not token or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        if ch.isascii() and (ch.isalnum() or ch in "_-"):
            continue
        return False
    return True


def decode_int(token):
    """Decode a bounded decimal integer, rejecting floats and junk suffixes."""
    if not token or len(token) > 19:
        raise ValueError("BAD_NUMBER")
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isascii() or not body.isdigit():
        raise ValueError("BAD_NUMBER")
    value = int(token)
    if value > INT64_MAX or value < -INT64_MAX - 1:
        raise ValueError("BAD_NUMBER")
    return value


def decode_positive(token):
    """Decode a strictly positive integer."""
    value = decode_int(token)
    if value <= 0:
        raise ValueError("RANGE")
    return value


def decode_nonnegative(token):
    """Decode an integer that may be zero."""
    value = decode_int(token)
    if value < 0:
        raise ValueError("RANGE")
    return value


def parse_key_value(token):
    """Decode exactly one `key=value` pair into a lower-case key."""
    if token.count("=") != 1:
        raise ValueError("SYNTAX")
    key, value = token.split("=")
    if not key or not value:
        raise ValueError("SYNTAX")
    return key.lower(), value


def validate_path(token):
    """Reject control characters and empty source paths."""
    if not token or len(token) > MAX_TOKEN_LEN:
        raise ValueError("SYNTAX")
    if any(ord(ch) < 33 or ord(ch) == 127 for ch in token):
        raise ValueError("SYNTAX")
    return token
