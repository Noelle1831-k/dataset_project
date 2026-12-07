"""Line tokenizer and strict scalar parsers for the CuisineConnect engine."""


class CommandError(Exception):
    """Carries the wire-level ERR code that the caller must print."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokenize(line):
    """Split a raw protocol line on runs of blanks."""
    tokens = []
    buf = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if len(buf) > 0:
                tokens.append(buf)
                buf = ""
        else:
            buf += ch
    if len(buf) > 0:
        tokens.append(buf)
    return tokens


def parse_int(tok):
    """Strict signed decimal integer; raises ERR SYNTAX on junk."""
    if tok is None or len(tok) == 0:
        raise CommandError("SYNTAX")
    start = 0
    neg = False
    if tok[0] == "-" or tok[0] == "+":
        neg = tok[0] == "-"
        start = 1
    if start >= len(tok):
        raise CommandError("SYNTAX")
    value = 0
    for i in range(start, len(tok)):
        if tok[i] < "0" or tok[i] > "9":
            raise CommandError("SYNTAX")
        value = value * 10 + (ord(tok[i]) - 48)
    return -value if neg else value


def parse_bounded(tok, low, high):
    """Parse an integer and enforce an inclusive domain window."""
    value = parse_int(tok)
    if value < low or value > high:
        raise CommandError("ARG")
    return value


def parse_arity(tokens, count):
    """Require an exact token count (verb included)."""
    if len(tokens) != count:
        raise CommandError("SYNTAX")


def parse_name(tok):
    """Restaurant/dish display name: one printable, non-empty token."""
    if tok is None or len(tok) == 0 or len(tok) > 24:
        raise CommandError("ARG")
    for ch in tok:
        if ch < "!" or ch > "~":
            raise CommandError("ARG")
    return tok


def parse_enum(tok, allowed):
    """Match one of a fixed set of upper-case keywords."""
    for item in allowed:
        if tok == item:
            return tok
    raise CommandError("ARG")


def parse_pair(tok):
    """Split `dish_id:qty` into two bounded integers."""
    if tok.count(":") != 1:
        raise CommandError("SYNTAX")
    left, right = tok.split(":")
    dish_id = parse_bounded(left, 1, 99999)
    qty = parse_bounded(right, 1, 50)
    return dish_id, qty


def parse_slot(tok):
    """Scheduling slot: -1 (unscheduled) or a 15-minute grid value."""
    value = parse_int(tok)
    if value == -1:
        return value
    if value < 0 or value > 1425:
        raise CommandError("ARG")
    if value % 15 != 0:
        raise CommandError("ARG")
    return value


def parse_status_filter(tok):
    """ORDERS filter accepting ALL or one concrete lifecycle status."""
    if tok == "ALL":
        return tok
    return parse_enum(tok, ["NEW", "CUSTOMIZED", "SCHEDULED", "CANCELED"])
