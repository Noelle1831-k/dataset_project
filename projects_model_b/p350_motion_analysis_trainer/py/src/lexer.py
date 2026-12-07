"""Line lexer, strict token decoders and per-command arity guards."""

MAX_TOKENS = 6
DIGITS = "0123456789"
NAME_EXTRA = "-_"


class LexError(Exception):
    """Raised when a raw line cannot be decoded into a command."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Return the whitespace separated tokens of one raw input line."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def decode_int(text, low, high):
    """Decode a strict base-10 integer constrained to the inclusive range."""
    body = text[1:] if text[0] in "+-" else text
    if not body or any(ch not in DIGITS for ch in body):
        raise LexError("ARG")
    value = int(text, 10)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def decode_name(text, limit=16):
    """Decode an identifier built from ASCII letters, digits, '-' and '_'."""
    if not text or len(text) > limit:
        raise LexError("ARG")
    for ch in text:
        if ch not in NAME_EXTRA and not ch.isascii():
            raise LexError("ARG")
        if ch.isascii() and not ch.isalnum() and ch not in NAME_EXTRA:
            raise LexError("ARG")
    return text


def decode_word(text):
    """Decode an uppercase domain word containing ASCII letters only."""
    if not text or not text.isascii() or not text.isalpha():
        raise LexError("ARG")
    return text.upper()


def require_arity(args, expected):
    """Enforce an exact argument count for a command."""
    if len(args) != expected:
        raise LexError("SYNTAX")
    return args


def parse_line(line):
    """Parse a raw line into (command, args) while validating token budget."""
    tokens = split_tokens(line)
    if not tokens:
        return "", []
    if len(tokens) > MAX_TOKENS:
        raise LexError("SYNTAX")
    return tokens[0].upper(), tokens[1:]
