"""Line tokenizer and typed decoders for the planner CLI."""

MAX_TOKENS = 14
_NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-.")


class LexError(Exception):
    """Raised when a line cannot be decoded into a command."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one raw input line into whitespace tokens."""
    tokens = line.strip().split()
    if not tokens:
        return None
    if len(tokens) > MAX_TOKENS:
        raise LexError("BAD_SYNTAX")
    return tokens


def command_of(tokens):
    """Return the upper-cased command word."""
    return tokens[0].upper()


def parse_pairs(tokens, allowed):
    """Decode `key=value` tokens, rejecting unknown or repeated keys."""
    pairs = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise LexError("BAD_SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("BAD_SYNTAX")
        if key not in allowed:
            raise LexError("BAD_ARG")
        if key in pairs:
            raise LexError("BAD_ARG")
        pairs[key] = value
    return pairs


def require(pairs, keys):
    """Ensure every required key is present."""
    for key in keys:
        if key not in pairs:
            raise LexError("BAD_ARG")
    return pairs


def decode_int(text, low, high):
    """Decode a base-10 integer strictly inside [low, high]."""
    body = text
    sign = 1
    if body[:1] == "-" or body[:1] == "+":
        sign = -1 if body[0] == "-" else 1
        body = body[1:]
    if not body or not body.isascii() or not body.isdigit():
        raise LexError("BAD_ARG")
    value = sign * int(body)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def decode_name(text):
    """Decode a bounded identifier made of safe printable characters."""
    if not text or len(text) > 24 or not set(text) <= _NAME_CHARS:
        raise LexError("BAD_ARG")
    if not text[0].isalpha():
        raise LexError("BAD_ARG")
    return text


def decode_choice(text, options):
    """Decode an enumerated lower-case keyword."""
    if text not in options:
        raise LexError("BAD_ARG")
    return text
