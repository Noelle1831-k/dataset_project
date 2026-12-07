"""Line tokenizer and typed field decoders for the planner CLI."""

MAX_FIELDS = 8
WORD_CHARS = set(
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_"
)


class Fault(Exception):
    """Failures carry one canonical error code and never abort the loop."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_argv(line):
    """Split a raw input line into an upper-cased command head and tokens."""
    parts = line.strip().split()
    if not parts:
        raise Fault("SYNTAX")
    return parts[0].upper(), parts[1:]


def decode_fields(tokens):
    """Decode `KEY=value` tokens into a field map, rejecting duplicates."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise Fault("SYNTAX")
        key, _, value = token.partition("=")
        if not key or not value:
            raise Fault("SYNTAX")
        name = key.upper()
        if name in fields:
            raise Fault("SYNTAX")
        fields[name] = value
    if len(fields) > MAX_FIELDS:
        raise Fault("SYNTAX")
    return fields


def require_keys(fields, allowed):
    """Reject keys that the command does not declare."""
    for name in fields:
        if name not in allowed:
            raise Fault("SYNTAX")


def scan_int(raw):
    """Parse a signed decimal string exactly, or return None."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or len(body) > 12:
        return None
    total = 0
    for char in body:
        if char < "0" or char > "9":
            return None
        total = total * 10 + (ord(char) - 48)
    return -total if raw.startswith("-") else total


def read_int(fields, key, low, high, required=True, default=0):
    """Read a bounded integer field with explicit missing/format/range faults."""
    if key not in fields:
        if required:
            raise Fault("ARG_MISSING")
        return default
    value = scan_int(fields[key])
    if value is None:
        raise Fault("BAD_INT")
    if value < low or value > high:
        raise Fault("RANGE")
    return value


def read_word(fields, key, low, high):
    """Read an identifier-like token limited to safe ASCII word characters."""
    if key not in fields:
        raise Fault("ARG_MISSING")
    raw = fields[key]
    if len(raw) < low or len(raw) > high:
        raise Fault("BAD_TEXT")
    for char in raw:
        if char not in WORD_CHARS:
            raise Fault("BAD_TEXT")
    return raw


def read_enum(fields, key, table, code):
    """Read a field whose value must appear in a supplied table."""
    if key not in fields:
        raise Fault("ARG_MISSING")
    raw = fields[key].lower()
    if raw not in table:
        raise Fault(code)
    return raw
