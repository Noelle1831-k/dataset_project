"""Line tokenizer and strict keyword-argument decoding."""


class LexError(Exception):
    """Raised when a command line cannot be decoded."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


COMMANDS = {"INIT", "SPAWN", "MOVE", "FIRE", "STEP", "ROLLBACK", "REPORT"}


def tokenize(line):
    """Split one protocol line on whitespace."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode tokens into a dictionary with duplicate detection."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs


def parse_int(pairs, key, low, high):
    """Read a bounded base-10 integer, rejecting partial numerals."""
    if key not in pairs:
        raise LexError("ARG")
    text = pairs[key]
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_text(pairs, key, allowed):
    """Read an enumerated upper-case token."""
    if key not in pairs:
        raise LexError("ARG")
    value = pairs[key].upper()
    if value not in allowed:
        raise LexError("ARG")
    return value


def decode_line(line):
    """Return (command, arguments) or a control-flow action."""
    tokens = tokenize(line)
    if not tokens:
        raise LexError("EMPTY")
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise LexError("SYNTAX")
        return command, {}
    if command not in COMMANDS:
        raise LexError("CMD")
    return command, parse_pairs(tokens[1:])
