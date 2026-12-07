import re

MAX_TOKEN = 63
MAX_INT = 1000000000
INT_PATTERN = re.compile(r"^-?\d+$")


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if token is None or not INT_PATTERN.match(token):
        return None
    value = int(token)
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value


def parse_nonneg(token):
    value = parse_int(token)
    if value is None or value < 0:
        return None
    return value


def parse_positive(token):
    value = parse_nonneg(token)
    if value is None or value <= 0:
        return None
    return value


def token_ok(token):
    if token is None:
        return False
    size = len(token)
    return size > 0 and size <= MAX_TOKEN


def has_arity(parts, expected):
    return len(parts) == expected


def parse_args(parts, expected):
    if len(parts) != expected:
        return None
    return parts


def upper_command(token):
    return token.upper()
