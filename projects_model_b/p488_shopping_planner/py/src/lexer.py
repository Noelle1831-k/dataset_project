"""Line tokenizer and primitive decoders for the planner protocol."""

class LexError(Exception):
    """A recoverable protocol error carrying an ERR code."""
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _word_ok(text, extra=""):
    """Return True when text is a compact identifier token."""
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-" + extra):
            return False
    return True


def parse_pair(token):
    """Split one key=value pair and validate its key spelling."""
    if "=" not in token:
        raise LexError("SYNTAX")
    key, value = token.split("=", 1)
    if not key or not value or not key.isalpha() or not key.islower():
        raise LexError("SYNTAX")
    if len(key) > 12:
        raise LexError("SYNTAX")
    return key, value


def lex_line(line):
    """Tokenize a command line into a command plus ordered field pairs."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > 7 or len(parts[0]) > 12:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    pairs = {}
    for token in parts[1:]:
        key, value = parse_pair(token)
        if key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return command, pairs


def decode_int(pairs, key, default=None):
    """Decode an optional decimal field, rejecting non-numeric values."""
    if key not in pairs:
        return default
    raw = pairs[key]
    if raw[0] in "+-":
        body = raw[1:]
    else:
        body = raw
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(raw, 10)
    if value < -2147483648 or value > 2147483647:
        raise LexError("ARG")
    return value


def field_token(pairs, key):
    """Fetch and validate a compact textual field."""
    raw = pairs.get(key)
    if raw is None or not _word_ok(raw):
        raise LexError("ARG")
    return raw


def allowed_keys(pairs, allowed):
    """Reject fields that are not part of the command contract."""
    for key in pairs:
        if key not in allowed:
            raise LexError("SYNTAX")
