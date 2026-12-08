"""Line tokenizer and strict scalar decoders for the sniper CLI."""


class LexError(Exception):
    """Carries a stable error code back to the command router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ParsedLine:
    """A normalized command and its ordered key=value fields."""

    def __init__(self, command, args):
        self.command = command
        self.args = args


def parse_line(raw):
    """Parse one non-blank input line, raising BAD_SYNTAX when malformed."""
    text = raw.strip()
    if not text:
        return None
    chunks = text.split()
    if len(chunks) > 9:
        raise LexError("BAD_SYNTAX")
    command = chunks[0].upper()
    if not command.isalnum() or len(command) > 15:
        raise LexError("BAD_SYNTAX")
    args = {}
    for chunk in chunks[1:]:
        if chunk.count("=") != 1:
            raise LexError("BAD_SYNTAX")
        key, value = chunk.split("=", 1)
        key = key.lower()
        if not key or not value or len(key) > 12 or len(value) > 64:
            raise LexError("BAD_SYNTAX")
        if not all("a" <= c <= "z" or c == "_" for c in key):
            raise LexError("BAD_SYNTAX")
        if key in args:
            raise LexError("BAD_SYNTAX")
        args[key] = value
    return ParsedLine(command, args)


def parse_int(text):
    """Decode a base-10 integer without accepting spaces or plus signs."""
    if not text or len(text) > 18:
        raise LexError("BAD_VALUE")
    digits = text[1:] if text.startswith("-") else text
    if not digits or not all("0" <= c <= "9" for c in digits):
        raise LexError("BAD_VALUE")
    return int(text)


def require_int(line, key, low, high):
    """Read a required bounded integer field."""
    value = line.args.get(key)
    if value is None:
        raise LexError("BAD_ARG")
    number = parse_int(value)
    if number < low or number > high:
        raise LexError("BAD_VALUE")
    return number


def optional_int(line, key, low, high, fallback):
    """Read an optional bounded integer field."""
    value = line.args.get(key)
    if value is None:
        return fallback
    number = parse_int(value)
    if number < low or number > high:
        raise LexError("BAD_VALUE")
    return number


def require_text(line, key, limit=64):
    """Read a required non-empty text field."""
    value = line.args.get(key)
    if value is None or not value or len(value) > limit:
        raise LexError("BAD_ARG")
    return value


def optional_text(line, key, fallback, limit=64):
    """Read a text field with a caller-supplied fallback."""
    value = line.args.get(key)
    if value is None:
        return fallback
    if not value or len(value) > limit:
        raise LexError("BAD_ARG")
    return value


def ensure_keys(line, allowed):
    """Reject keys outside a command's declared field table."""
    for key in line.args:
        if key not in allowed:
            raise LexError("BAD_ARG")


def require_no_args(line):
    """Reject fields on commands that take no arguments."""
    if line.args:
        raise LexError("BAD_ARG")
