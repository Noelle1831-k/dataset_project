"""Line tokenizer and typed field decoding for the advisor CLI."""

class LexError(Exception):
    """Carries a stable ERR code for malformed input."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one raw input line into whitespace tokens."""
    return line.strip().split()


def command_name(tokens):
    """Return the uppercase command word or reject it."""
    if not tokens:
        raise LexError("SYNTAX")
    cmd = tokens[0]
    if not cmd.isalpha() or not cmd.isupper():
        raise LexError("SYNTAX")
    return cmd


def parse_int(raw, low, high):
    """Decode a strict non-negative base-10 integer in an inclusive range."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        raise LexError("ARG")
    if len(body) > 1 and body[0] == "0":
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def parse_fields(tokens, allowed):
    """Decode key=value tokens, rejecting duplicates and unknown keys."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not key or not value or key not in allowed or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return fields


def require_fields(fields, required):
    """Ensure every required key is present."""
    for key in required:
        if key not in fields:
            raise LexError("SYNTAX")


def check_ident(raw, max_len, dash=False):
    """Validate a compact identifier token."""
    if not 1 <= len(raw) <= max_len:
        raise LexError("SYNTAX")
    allowed = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")
    if dash:
        allowed.add("-")
    if any(ch not in allowed for ch in raw):
        raise LexError("SYNTAX")
    return raw
