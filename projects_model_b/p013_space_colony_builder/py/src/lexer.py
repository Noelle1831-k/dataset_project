"""Line tokenizer and deterministic token validators."""

COMMANDS = ("FOUND", "BUILD", "ADVANCE", "DEMOLISH", "STATUS", "RANK", "UNDO", "EXIT", "QUIT")
MIN_TICKS = 1
MAX_TICKS = 100


def tokenize(line):
    """Split a protocol line on ASCII whitespace."""
    return line.strip().split()


def upper(token):
    """Canonicalize a command or domain keyword."""
    return token.upper()


def parse_int(token, low, high):
    """Strictly decode a bounded decimal integer, or return None."""
    if token is None or not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isdigit():
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_ident(token):
    """Accept short lowercase identifiers beginning with a letter."""
    if token is None or not (1 <= len(token) <= 31):
        return False
    if token[0] < "a" or token[0] > "z":
        return False
    for ch in token:
        if not (("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True
