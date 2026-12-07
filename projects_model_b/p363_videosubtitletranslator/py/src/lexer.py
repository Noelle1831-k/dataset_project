"""Line tokenizer and typed field decoders for the renderer protocol."""

KEY_MAX = 12
VAL_MAX = 32
SLUG_MAX = 24
INT_MAX = 10 ** 9


class LexError(Exception):
    """Raised when a protocol line violates syntax or bounds."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_name(text):
    if not text or len(text) > KEY_MAX:
        return False
    for ch in text:
        if ch.isalpha() or ch.isdigit() or ch == "_":
            continue
        return False
    return True


def split_tokens(line):
    """Split a raw line into whitespace separated tokens."""
    return [tok for tok in line.strip().split() if tok]


def parse_line(line):
    """Return (verb, fields) for one protocol line."""
    tokens = split_tokens(line)
    if not tokens:
        raise LexError("SYNTAX")
    verb = tokens[0].upper()
    if not _is_name(verb):
        raise LexError("SYNTAX")
    fields = {}
    for tok in tokens[1:]:
        if tok.count("=") != 1:
            raise LexError("SYNTAX")
        key, raw = tok.split("=", 1)
        if not _is_name(key) or len(raw) > VAL_MAX or not raw:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = raw
    return verb, fields


def parse_int(raw, low, high):
    """Decode a bounded non-negative integer token."""
    if raw is None or not raw.isdigit() or len(raw) > 12:
        raise LexError("ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_word(raw, low_len=1, high_len=SLUG_MAX):
    """Decode a lowercase identifier token."""
    if raw is None or not (low_len <= len(raw) <= high_len):
        raise LexError("ARG")
    for ch in raw:
        if not (ch.islower() or ch.isdigit() or ch == "_"):
            raise LexError("ARG")
    return raw


def parse_enum(raw, allowed):
    """Decode a token restricted to a fixed vocabulary."""
    if raw is None or raw not in allowed:
        raise LexError("ARG")
    return raw


def has_only(fields, allowed):
    """Reject unknown field keys with a syntax error."""
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX")


def require(fields, names):
    """Ensure every required field key is present."""
    for name in names:
        if name not in fields:
            raise LexError("ARG")
