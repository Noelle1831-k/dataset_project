"""Line tokenizer and strict argument decoding for the palette protocol."""

MAX_LINE = 1024


class LexError(Exception):
    """Carries an ERR code while preserving a recoverable parser failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Token:
    """A raw key/value spelling before numeric or domain validation."""

    __slots__ = ("key", "value")

    def __init__(self, key, value):
        self.key = key
        self.value = value


def tokenize(line):
    """Split one protocol line into a command word and argument tokens."""
    if len(line) > MAX_LINE:
        raise LexError("RANGE")
    words = line.split()
    if not words:
        return "", []
    command = words[0]
    tokens = []
    for word in words[1:]:
        if "=" not in word:
            raise LexError("SYNTAX")
        key, value = word.split("=", 1)
        if not key or not value or "=" in value:
            raise LexError("SYNTAX")
        tokens.append(Token(key, value))
    return command, tokens


def validate_args(tokens, allowed):
    """Reject unknown or repeated keys and return a plain argument mapping."""
    args = {}
    for token in tokens:
        if token.key not in allowed or token.key in args:
            raise LexError("SYNTAX")
        args[token.key] = token.value
    return args


def parse_int(text):
    """Parse a strict signed decimal integer without whitespace or signs glitches."""
    if not text:
        raise LexError("BAD_ARG")
    start = 0
    if text[0] == "-":
        start = 1
    if start == len(text):
        raise LexError("BAD_ARG")
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            raise LexError("BAD_ARG")
    sign = -1 if start == 1 else 1
    value = sign * int(text[start:])
    if value < -(2**63) or value > 2**63 - 1:
        raise LexError("RANGE")
    return value


def parse_range(text, low, high):
    """Parse an integer and enforce an inclusive domain range."""
    value = parse_int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def require(args, *keys):
    """Emit SYNTAX when a mandatory field is absent."""
    for key in keys:
        if key not in args:
            raise LexError("SYNTAX")
