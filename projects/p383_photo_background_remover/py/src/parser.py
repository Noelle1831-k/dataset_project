"""Line tokenizer and strict integer/identifier validation helpers."""


class Err(Exception):
    """Protocol-level failure carrying a stable error code."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail

    def render(self):
        if self.detail:
            return "ERR " + self.code + " " + self.detail
        return "ERR " + self.code


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse a plain decimal integer, rejecting floats and plus signs."""
    if tok is None:
        raise Err("ARGS")
    i = 0
    if i < len(tok) and tok[i] == "-":
        i += 1
    if i >= len(tok):
        raise Err("ARGS")
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            raise Err("ARGS")
        i += 1
    return int(tok)


def in_range(value, low, high):
    """Clamp-free range guard returning the value when accepted."""
    if value < low or value > high:
        raise Err("RANGE")
    return value


def valid_id(text):
    """Identifiers are 1..12 lowercase ascii letters, digits or underscores."""
    if not text or len(text) > 12:
        return False
    for ch in text:
        if ch >= "a" and ch <= "z":
            continue
        if ch >= "0" and ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def need_id(text):
    """Validate an identifier token or raise a syntax error."""
    if not valid_id(text):
        raise Err("SYNTAX")
    return text


def need_argc(args, count):
    """Enforce an exact argument count for a command."""
    if len(args) != count:
        raise Err("ARGS")
    return args
