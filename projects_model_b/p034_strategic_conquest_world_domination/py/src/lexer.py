"""Line tokenizer and typed argument decoding for the conquest CLI."""

MAX_LINE = 400
MAX_ARGS = 8
VERBS = (
    "INIT", "RECRUIT", "MARCH", "FORTIFY", "TICK", "ROLLBACK",
    "INSPECT", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT",
)


class LexError(Exception):
    """Raised when a command line cannot be decoded; code is printed as ERR."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(raw):
    """Decode a bounded base-10 integer literal without float syntax."""
    if not raw:
        raise LexError("BAD_ARG")
    text = raw[1:] if raw[0] in "+-" else raw
    if not text or not text.isdigit() or len(text) > 12:
        raise LexError("BAD_ARG")
    value = int(raw, 10)
    if value < -2000000000 or value > 2000000000:
        raise LexError("BAD_ARG")
    return value


def parse_line(raw):
    """Return (verb, args) or raise LexError; blank lines raise EMPTY."""
    line = raw.strip()
    if not line:
        raise LexError("EMPTY")
    if len(line) > MAX_LINE:
        raise LexError("TOO_LONG")
    parts = line.split()
    verb = parts[0].upper()
    if verb not in VERBS:
        raise LexError("UNKNOWN_CMD")
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("BAD_TOKEN")
        key, _, value = token.partition("=")
        key = key.lower()
        if not key or not value:
            raise LexError("BAD_ARG")
        if key in args:
            raise LexError("DUP_KEY")
        if len(args) >= MAX_ARGS:
            raise LexError("TOO_MANY_ARGS")
        args[key] = value
    return verb, args


def int_arg(args, key, low, high):
    """Read one bounded integer argument, or raise LexError."""
    if key not in args:
        raise LexError("MISSING_ARG")
    value = decode_int(args[key])
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def token_arg(args, key, allowed):
    """Read one enumerable token argument, or raise LexError."""
    if key not in args:
        raise LexError("MISSING_ARG")
    value = args[key].upper()
    if value not in allowed:
        raise LexError("BAD_ARG")
    return value
