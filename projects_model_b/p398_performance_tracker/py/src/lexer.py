"""Strict line tokenization and typed argument decoding."""

KEY_CHARS = set("abcdefghijklmnopqrstuvwxyz_0123456789")
WORD_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class LexError(Exception):
    """A syntax or argument error with a protocol status code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(token):
    """Decode a strict signed decimal integer."""
    if token is None or token == "":
        raise LexError("ARG")
    body = token[1:] if token[0] == "-" else token
    if body == "" or not body.isdigit():
        raise LexError("ARG")
    return int(token)


def decode_word(token, limit=24):
    """Validate a bounded ASCII identifier token."""
    if token is None or len(token) == 0 or len(token) > limit:
        raise LexError("ARG")
    if any(ch not in WORD_CHARS for ch in token):
        raise LexError("ARG")
    return token


def tokenize(line):
    """Return an uppercased command and a fresh key/value map."""
    parts = line.strip().split()
    if not parts:
        return "", {}
    command = parts[0].upper()
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = part.split("=", 1)
        if key == "" or value == "":
            raise LexError("SYNTAX")
        if any(ch not in KEY_CHARS for ch in key):
            raise LexError("SYNTAX")
        key = key.lower()
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args


def check_keys(args, allowed, required=()):
    """Reject unknown keys and report absent required keys."""
    if any(key not in allowed for key in args):
        raise LexError("SYNTAX")
    if any(key not in args for key in required):
        raise LexError("ARG")


def bounded_int(args, key, low, high, default=None):
    """Read an optional bounded integer argument."""
    if key not in args:
        if default is None:
            raise LexError("ARG")
        return default
    value = decode_int(args[key])
    if value < low or value > high:
        raise LexError("ARG")
    return value


def metric_name(args, key="metric"):
    """Read and normalize a metric selector."""
    if key not in args:
        raise LexError("ARG")
    value = args[key].lower()
    if value not in ("speed", "agility", "accuracy"):
        raise LexError("ARG")
    return value
