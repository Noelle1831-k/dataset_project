"""Line tokenizer and typed decoders with explicit error codes."""

MAX_ID = 32
DIGITS = "0123456789"
HEX = "0123456789ABCDEFabcdef"


class LexError(Exception):
    """A recoverable protocol error carrying a canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_id(raw):
    """Validate a bounded identifier made of letters, digits, _ or -."""
    if not raw or len(raw) > MAX_ID:
        raise LexError("BAD_ARG")
    for ch in raw:
        if not (ch.isalnum() or ch in "_-"):
            raise LexError("BAD_ARG")
    return raw


def decode_int(raw, low=0, high=None):
    """Decode a non-negative decimal integer within an optional range."""
    if not raw or all(ch not in DIGITS for ch in raw):
        raise LexError("BAD_ARG")
    value = int(raw)
    if value < low or (high is not None and value > high):
        raise LexError("BAD_ARG")
    return value


def decode_color(raw):
    """Decode an RRGGBB colour into a packed 24-bit integer."""
    body = raw[1:] if raw.startswith("#") else raw
    if len(body) != 6 or any(ch not in HEX for ch in body):
        raise LexError("BAD_ARG")
    return int(body, 16)


def color_text(value):
    """Render a packed colour in canonical uppercase form."""
    return "#%06X" % value


def parse_line(line):
    """Split a non-blank line into an upper-case verb and unique key=value args."""
    parts = line.strip().split()
    if not parts:
        return None, {}
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("BAD_SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            raise LexError("BAD_SYNTAX")
        args[key] = value
    return command, args


def require_args(args, keys):
    """Reject missing or extra keys while preserving argument order."""
    if len(args) != len(keys) or any(key not in args for key in keys):
        raise LexError("BAD_ARG")
    return [args[key] for key in keys]
