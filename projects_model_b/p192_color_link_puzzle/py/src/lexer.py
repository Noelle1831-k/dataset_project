"""Line tokenizer and typed integer decoders for the Color Link CLI."""


class LexError(Exception):
    """Carries a stable ERR code up to the command router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line into an upper-case verb and key=value pairs."""
    parts = line.strip().split()
    command = parts[0].upper()
    pairs = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, raw = item.split("=", 1)
        key = key.lower()
        if not key or not raw or key in pairs:
            raise LexError("ARG")
        pairs[key] = raw
    return command, pairs


def ensure_allowed(pairs, allowed):
    """Reject keys that the selected command does not understand."""
    for key in pairs:
        if key not in allowed:
            raise LexError("ARG")


def to_int(raw):
    """Decode a canonical base-10 integer, including a leading minus."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        raise LexError("ARG")
    return int(raw)


def get_int(pairs, key, default=None):
    """Return a decoded integer or a documented default."""
    if key not in pairs:
        if default is None:
            raise LexError("ARG")
        return default
    return to_int(pairs[key])


def get_required(pairs, key):
    """Return a mandatory integer argument."""
    if key not in pairs:
        raise LexError("ARG")
    return to_int(pairs[key])


def in_range(value, low, high, code="BOUNDS"):
    """Validate an inclusive integer interval."""
    if value < low or value > high:
        raise LexError(code)
    return value


def no_args(pairs):
    """Reject all arguments for a nullary command."""
    if pairs:
        raise LexError("ARG")
