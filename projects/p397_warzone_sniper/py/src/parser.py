"""Token and primitive argument parsing for the sniper mission shell."""

VALID_ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    """Split a command line on arbitrary runs of whitespace."""
    return line.strip().split()


def parse_int(text):
    """Parse a strict signed 32-bit decimal integer, rejecting floats and junk."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None
    value = int(text)
    if value < -2147483647 or value > 2147483647:
        return None
    return value


def valid_identifier(text):
    """Identifiers are bounded and contain only printable word characters."""
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if ch not in VALID_ID_CHARS:
            return False
    return True


def within(value, low, high):
    """Inclusive integer range guard shared by every command validator."""
    return value >= low and value <= high


def parse_command(line):
    """Return an uppercase command word and its untouched argument tokens."""
    tokens = tokenize(line)
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]
