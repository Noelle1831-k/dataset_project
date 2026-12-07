"""Line tokenizer and strictly typed argument parsers."""

MODES = ("walk", "bike", "bus", "train", "car", "ferry")
FIELDS = ("name", "mode", "start", "end", "dist", "cost")
KEYS = ("cost", "dist", "dur", "value")

ID_MAX = 16
NAME_MAX = 24
START_MAX = 1440
DIST_MAX = 100000
COST_MAX = 1000000
K_MAX = 200


class ParseError(Exception):
    """Carries one of the fixed ERR codes."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split on any run of blanks; tabs are blanks too."""
    return line.split()


def _digits(text):
    if not text:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token, lo, hi):
    """Signed decimal integer inside [lo, hi]; no sign inside digits."""
    sign = 1
    body = token
    if body[:1] == "-":
        sign = -1
        body = body[1:]
    elif body[:1] == "+":
        raise ParseError("ARG")
    if not _digits(body):
        raise ParseError("ARG")
    value = sign * int(body)
    if value < lo or value > hi:
        raise ParseError("ARG")
    return value


def parse_id(token):
    if len(token) < 1 or len(token) > ID_MAX:
        raise ParseError("ID")
    for ch in token:
        if "0" <= ch <= "9" or "a" <= ch <= "z" or "A" <= ch <= "Z" or ch == "_" or ch == "-":
            continue
        raise ParseError("ID")
    return token


def parse_name(token):
    if len(token) < 1 or len(token) > NAME_MAX:
        raise ParseError("ARG")
    for ch in token:
        if ch.isspace() or ord(ch) < 33 or ord(ch) > 126:
            raise ParseError("ARG")
    return token


def parse_mode(token):
    low = token.lower()
    if low not in MODES:
        raise ParseError("ARG")
    return low


def parse_field(token):
    low = token.lower()
    if low not in FIELDS:
        raise ParseError("ARG")
    return low


def parse_key(token):
    low = token.lower()
    if low not in KEYS:
        raise ParseError("ARG")
    return low


def parse_optional_int(token, lo, hi):
    """Accepts the wildcard token '*' or an integer in range."""
    if token == "*":
        return None
    return parse_int(token, lo, hi)


def require_args(args, count):
    if len(args) != count:
        raise ParseError("SYNTAX")
    return args
