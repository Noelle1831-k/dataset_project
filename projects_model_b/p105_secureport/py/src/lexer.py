"""Tokenizer and strict scalar decoders for SecurePort."""


class LexError(Exception):
    """Raised when a line cannot be tokenized or decoded."""


def tokenize(line):
    """Split a non-empty protocol line into whitespace tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, low, high):
    """Decode a base-10 integer inside an inclusive range, or return None."""
    if token is None or token == "" or token in ("+", "-"):
        return None
    digits = token[1:] if token[0] in "+-" else token
    if not digits.isdigit():
        return None
    try:
        value = int(token, 10)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def normalize(token):
    """Normalize command, field, protocol and tier tokens."""
    return token.upper() if token is not None else ""


def parse_rollback(tokens):
    """Decode the optional positive rollback depth."""
    if len(tokens) == 0:
        return 1
    if len(tokens) != 1:
        return None
    return parse_int(tokens[0], 1, 1000000)


def parse_limit(tokens):
    """Decode the optional non-negative leaderboard limit."""
    if len(tokens) == 0:
        return None
    if len(tokens) != 1:
        return False
    return parse_int(tokens[0], 0, 1000000)
