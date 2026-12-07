"""Line tokenizer and typed argument decoding for the recovery CLI."""

MAX_LINE = 4096
REQUIRED = object()
COMMANDS = (
    "REGISTER", "MILESTONE", "UPDATE", "REPORT",
    "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT",
)


class LexError(Exception):
    """Raised when a raw line cannot be decoded into typed arguments."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(raw):
    """Split one raw input line on whitespace, dropping empty fragments."""
    if len(raw) > MAX_LINE:
        raise LexError("SYNTAX")
    return [part for part in raw.strip().split() if part]


def decode_command(tokens):
    """Return the upper-cased command head, rejecting unknown verbs."""
    head = tokens[0].upper()
    if head not in COMMANDS:
        raise LexError("UNKNOWN_CMD")
    return head


def decode_pairs(tokens):
    """Decode trailing key=value fields into a flat lowercase dictionary."""
    pairs = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, _, value = token.partition("=")
        key = key.strip().lower()
        value = value.strip()
        if not key or not value:
            raise LexError("SYNTAX")
        if key in pairs:
            raise LexError("ARG")
        pairs[key] = value
    return pairs


def is_integer_text(text):
    """Check that the text is an optionally signed run of ASCII digits."""
    body = text[1:] if text[:1] in ("-", "+") else text
    return bool(body) and body.isdigit() and body.isascii()


def decode_int(pairs, key, lo, hi, default=REQUIRED):
    """Read a bounded integer field, enforcing an explicit range."""
    if key not in pairs:
        if default is REQUIRED:
            raise LexError("ARG")
        return default
    text = pairs[key]
    if not is_integer_text(text):
        raise LexError("ARG")
    value = int(text)
    if value < lo or value > hi:
        raise LexError("RANGE")
    return value


def decode_word(pairs, key, allowed, default=REQUIRED):
    """Read a lower-cased enumerable field from a closed vocabulary."""
    if key not in pairs:
        if default is REQUIRED:
            raise LexError("ARG")
        return default
    value = pairs[key].lower()
    if value not in allowed:
        raise LexError("ARG")
    return value


def reject_extra(pairs, allowed):
    """Fail when the caller supplied any field outside the allowed set."""
    for key in pairs:
        if key not in allowed:
            raise LexError("ARG")
    return True
