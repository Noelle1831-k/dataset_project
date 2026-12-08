"""Line tokenizer plus typed decoders and bounds validators for the CLI."""

MAX_VALUE_LEN = 16
INT_LIMIT = 1 << 40


class LexError(Exception):
    """Syntax or argument fault carrying a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Split one raw line into whitespace-separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_line(line):
    """Return (verb, fields) for a protocol line, raising LexError on syntax."""
    tokens = split_tokens(line)
    if not tokens:
        raise LexError("SYNTAX")
    verb = tokens[0].upper()
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, _, value = token.partition("=")
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return verb, fields


def to_int(value):
    """Decode a decimal integer token without relying on float parsing."""
    body = value[1:] if value[:1] in ("-", "+") else value
    if not body or not body.isdigit() or len(body) > 18:
        raise LexError("ARG")
    magnitude = int(body)
    negative = value[:1] == "-"
    return -magnitude if negative else magnitude


def bounded_int(fields, key, low, high, required=True):
    """Fetch an integer field and enforce the inclusive range [low, high]."""
    if key not in fields:
        if required:
            raise LexError("ARG")
        return None
    number = to_int(fields[key])
    if number < low or number > high:
        raise LexError("RANGE")
    return number


def text_field(fields, key, required=True):
    """Fetch a short lowercase token field, or None when optional and absent."""
    if key not in fields:
        if required:
            raise LexError("ARG")
        return None
    value = fields[key]
    if len(value) > MAX_VALUE_LEN:
        raise LexError("ARG")
    return value


def token_ok(value):
    """Accept only lowercase alphanumeric identifier tokens."""
    if not value:
        return False
    for ch in value:
        code = ord(ch)
        if 97 <= code <= 122 or 48 <= code <= 57 or code == 95:
            continue
        return False
    return True


def require_keys(fields, allowed):
    """Reject any provided key outside the command's allow-list."""
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX")
