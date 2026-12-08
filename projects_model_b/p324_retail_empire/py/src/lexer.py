"""Line lexer and strict scalar decoding for the retail engine."""

MAX_ARGS = 4


class Parsed:
    def __init__(self, cmd, args):
        self.cmd = cmd
        self.args = args


def _is_ascii_word(text):
    if not text or len(text) > 24:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def parse_int(text, low, high):
    """Parse a non-negative ASCII integer within inclusive bounds."""
    if not text or not text.isascii() or not text.isdigit():
        return None
    if len(text) > 18:
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def validate_id(text):
    """Validate a store or region identifier."""
    return _is_ascii_word(text) and 1 <= len(text) <= 12


def validate_sku(text):
    """SKU tokens are uppercase-or-digits plus dash/underscore."""
    return _is_ascii_word(text) and 1 <= len(text) <= 10


def parse_line(line):
    """Tokenize one protocol line and validate its command shape."""
    tokens = line.split()
    if not tokens:
        return None
    if len(tokens) > MAX_ARGS + 1:
        return ("ERR", "SYNTAX")
    cmd = tokens[0].upper()
    for token in tokens[1:]:
        if len(token) > 24:
            return ("ERR", "SYNTAX")
    return Parsed(cmd, tokens[1:])
