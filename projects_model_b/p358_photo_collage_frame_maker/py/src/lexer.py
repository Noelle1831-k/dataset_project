"""Tokenizer and typed decoders for the collage command stream."""

FRAMES = ("NONE", "OAK", "GOLD", "FILM", "LINEN")


def tokenize(line):
    """Split a trimmed command line without treating quotes specially."""
    return line.strip().split()


def valid_id(value):
    if not 1 <= len(value) <= 16:
        return False
    return all(ch.isascii() and (ch.isalnum() or ch in "_-") for ch in value)


def decode_int(token, low, high):
    """Decode a strict decimal integer inside the inclusive bounds."""
    body = token[1:] if token[:1] in ("+", "-") else token
    if not body or not body.isdigit():
        return None
    try:
        value = int(token, 10)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def decode_choice(value, choices):
    """Normalize and validate an enumerated token."""
    upper = value.upper()
    return upper if upper in choices else None


def decode_field(token):
    """Split one key=value update/filter fragment."""
    if "=" not in token:
        return None, None
    key, value = token.split("=", 1)
    if not key or not value:
        return None, None
    return key.lower(), value
