"""Line tokenizer and strict scalar decoders for the graphics protocol."""
import re

ID_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,15}$")
MAX_INT_DIGITS = 12


def tokenize(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.split()


def parse_int(token):
    """Decode a strict base-10 integer, returning None for malformed tokens."""
    if token is None or token == "":
        return None
    negative = token[0] == "-"
    body = token[1:] if negative else token
    if not body or len(body) > MAX_INT_DIGITS or not body.isdigit():
        return None
    value = int(body)
    return -value if negative else value


def valid_id(token):
    """Return true when the token is a legal document identifier."""
    return bool(token and ID_PATTERN.fullmatch(token))


def split_assignment(token):
    """Split a search token at its first equals sign."""
    if "=" not in token:
        return None
    left, right = token.split("=", 1)
    if not left or right == "":
        return None
    return left, right


def split_filter(token):
    """Split a filter into field, comparison operator, and literal value."""
    for operator in ("<=", ">=", "=", "<", ">"):
        position = token.find(operator)
        if position > 0 and position + len(operator) < len(token):
            return (token[:position], operator,
                    token[position + len(operator):])
    return None


def range_operator(left):
    """Split a filter field from an optional trailing comparison operator."""
    for operator in ("<=", ">=", "<", ">"):
        if left.endswith(operator):
            return left[:-len(operator)], operator
    return left, "="


def to_upper(token):
    """Uppercase a protocol keyword without raising on missing input."""
    return token.upper() if token else ""
