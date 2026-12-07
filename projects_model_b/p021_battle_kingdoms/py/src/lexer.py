"""Line tokenizer and typed field decoders for the Battle Kingdoms CLI."""

MAX_NAME_LEN = 16
MAX_RESOURCE = 999999
MAX_BUILDINGS = 200
MAX_UNITS = 5000
BUILD_LIMIT = 50
RECRUIT_LIMIT = 500


class ArgError(Exception):
    """Raised when a command argument violates syntax or numeric bounds."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_letter(ch):
    """Return True for an ASCII letter, matching the C and JS ports."""
    return "a" <= ch <= "z" or "A" <= ch <= "Z"


def is_digit(ch):
    """Return True for an ASCII decimal digit."""
    return "0" <= ch <= "9"


def tokenize(line):
    """Split one raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def require_args(tokens, expected):
    """Guard that the token list holds exactly the expected arity."""
    if len(tokens) != expected:
        raise ArgError("ARG_COUNT")


def parse_name(token):
    """Decode a kingdom identifier into its canonical lowercase form."""
    if len(token) == 0 or len(token) > MAX_NAME_LEN:
        raise ArgError("NAME")
    if not is_letter(token[0]):
        raise ArgError("NAME")
    for ch in token:
        if not (is_letter(ch) or is_digit(ch) or ch == "_"):
            raise ArgError("NAME")
    return token.lower()


def parse_int(token, low, high):
    """Decode an unsigned decimal literal and enforce inclusive bounds."""
    if len(token) == 0:
        raise ArgError("INT")
    for ch in token:
        if not is_digit(ch):
            raise ArgError("INT")
    value = int(token)
    if value < low or value > high:
        raise ArgError("RANGE")
    return value


def parse_choice(token, allowed, code):
    """Decode a keyword token from a table, raising the category error code."""
    upper = token.upper()
    if upper not in allowed:
        raise ArgError(code)
    return upper
