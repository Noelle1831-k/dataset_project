"""Line tokenizer and typed field decoders for the QuickLearn protocol."""

ALLOWED = {
    "REGISTER": {"id", "title", "category", "level", "minutes", "rating", "format"},
    "UPDATE": {"id", "title", "category", "level", "minutes", "rating", "format"},
    "REMOVE": {"id"},
    "ROLLBACK": {"steps"},
    "FILTER": {"id", "category", "level", "max_minutes", "min_rating", "format"},
    "LEADERBOARD": {"top", "category"},
    "REPORT": set(),
    "EXIT": set(),
    "QUIT": set(),
}
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class LexError(Exception):
    """A protocol error carrying a stable public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-empty input line into an upper-case verb and fields."""
    words = line.strip().split()
    if not words:
        raise LexError("SYNTAX")
    command = words[0].upper()
    if command not in ALLOWED:
        raise LexError("SYNTAX")
    fields = {}
    for word in words[1:]:
        if word.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = word.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        if key not in ALLOWED[command]:
            raise LexError("ARG")
        fields[key] = value
    return command, fields


def require(fields, key):
    """Fetch a mandatory field or report a missing argument."""
    if key not in fields:
        raise LexError("ARG")
    return fields[key]


def parse_int(fields, key, low, high, default=None, required=False):
    """Decode a bounded unsigned decimal integer."""
    if key not in fields:
        if required:
            raise LexError("ARG")
        return default
    raw = fields[key]
    if not raw.isdigit():
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def parse_name(fields, key, limit, required=False):
    """Decode an ASCII identifier/text token and enforce its length."""
    if key not in fields:
        if required:
            raise LexError("ARG")
        return None
    raw = fields[key]
    if not raw or len(raw) > limit:
        raise LexError("ARG")
    for char in raw:
        if char not in NAME_CHARS:
            raise LexError("ARG")
    return raw
