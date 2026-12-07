"""Line tokenizer and strict scalar decoders for the TaskMaster protocol."""


class LexError(Exception):
    """Protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_uint(raw, low, high):
    """Decode an unsigned decimal integer inside an inclusive range."""
    if not raw or not raw.isascii() or not raw.isdigit():
        raise LexError("SYNTAX")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def clean_word(raw, name, limit):
    """Validate a whitespace-free word used by titles and tags."""
    if not raw or len(raw) > limit:
        raise LexError("ARG")
    for ch in raw:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-.")):
            raise LexError("ARG")
    return raw


def tokenize(line):
    """Split a command line into its verb and key/value argument map."""
    parts = line.split()
    if not parts:
        raise LexError("SYNTAX")
    verb = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("ARG")
        args[key] = value
    return verb, args


def require_keys(args, allowed, needed=0):
    """Reject unknown keys and enforce an optional minimum field count."""
    for key in args:
        if key not in allowed:
            raise LexError("ARG")
    if len(args) < needed:
        raise LexError("ARG")
    return args


def bool_word(raw):
    """Decode the two accepted boolean spellings."""
    if raw == "true":
        return True
    if raw == "false":
        return False
    raise LexError("SYNTAX")
