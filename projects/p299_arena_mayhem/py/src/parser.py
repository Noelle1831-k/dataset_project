"""Line tokenizer and strict scalar parsers for Arena Mayhem."""

DIGITS = "0123456789"
LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"
ID_CHARS = LETTERS + DIGITS + "_"
INT_LIMIT = 1000000000


class CmdError(Exception):
    """Parse or validation failure carrying a protocol error code."""

    def __init__(self, code):
        self.code = code
        super().__init__(code)


def split_tokens(line):
    return line.strip().split()


def parse_int(tok):
    if tok is None or len(tok) == 0:
        raise CmdError("ARG")
    negative = tok[0] == "-"
    body = tok[1:] if negative else tok
    if len(body) == 0 or len(body) > 9:
        raise CmdError("ARG")
    for ch in body:
        if ch not in DIGITS:
            raise CmdError("ARG")
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    if negative:
        value = -value
    if value < -INT_LIMIT or value > INT_LIMIT:
        raise CmdError("ARG")
    return value


def parse_bounded(tok, low, high):
    value = parse_int(tok)
    if value < low or value > high:
        raise CmdError("ARG")
    return value


def parse_id(tok):
    if tok is None or len(tok) < 1 or len(tok) > 8:
        raise CmdError("ARG")
    if tok[0] not in LETTERS:
        raise CmdError("ARG")
    for ch in tok[1:]:
        if ch not in ID_CHARS:
            raise CmdError("ARG")
    return tok


def parse_uint(tok):
    value = parse_int(tok)
    if value < 0:
        raise CmdError("ARG")
    return value


def require_arity(tokens, expected):
    if len(tokens) != expected:
        raise CmdError("SYNTAX")
