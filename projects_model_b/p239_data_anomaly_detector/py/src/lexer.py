"""Line tokenizer and typed argument decoding for the anomaly CLI."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
NAME_CHARS = ID_CHARS + "./:"
MAX_ID = 24
MAX_NAME = 32


class LexError(Exception):
    """A protocol error carrying a stable machine-readable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def normalize_command(raw):
    """Uppercase a command token while preserving argument values."""
    if not raw or len(raw) > 16:
        raise LexError("SYNTAX")
    return raw.upper()


def split_tokens(line):
    """Split a protocol line into command and key=value tokens."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    return normalize_command(parts[0]), parts[1:]


def decode_int(raw, low, high):
    """Decode a bounded decimal integer without accepting odd spellings."""
    text = raw.strip()
    if not text or len(text) > 12:
        raise LexError("BAD_ARG")
    sign = 1
    body = text
    if body[0] in "+-":
        sign = -1 if body[0] == "-" else 1
        body = body[1:]
    if not body or not body.isdigit():
        raise LexError("BAD_ARG")
    if len(body) > 1 and body[0] == "0":
        raise LexError("BAD_ARG")
    value = sign * int(body)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def decode_id(raw):
    """Validate and return a series identifier."""
    if not 1 <= len(raw) <= MAX_ID or any(ch not in ID_CHARS for ch in raw):
        raise LexError("BAD_ARG")
    return raw


def decode_name(raw):
    """Validate and return a display name."""
    if not 1 <= len(raw) <= MAX_NAME or any(ch not in NAME_CHARS for ch in raw):
        raise LexError("BAD_ARG")
    return raw


def parse_pairs(tokens):
    """Parse unique key=value tokens into a dictionary."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or key in pairs or not value:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs


def require_keys(pairs, required):
    """Require an exact set of argument names."""
    if set(pairs) != set(required):
        raise LexError("BAD_ARG")
    return pairs


def allow_keys(pairs, required, optional=()):
    """Require mandatory names and permit a closed optional set."""
    keys = set(pairs)
    if not set(required) <= keys or not keys <= set(required) | set(optional):
        raise LexError("BAD_ARG")
    return pairs
