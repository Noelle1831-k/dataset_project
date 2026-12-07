"""Line tokenizer and typed argument decoders for City Sprint."""

ALLOWED_ID = "abcdefghijklmnopqrstuvwxyz0123456789_"
MAX_ID = 12


class ParseError(Exception):
    """Carries the stable ERR code emitted by the CLI."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line into command and key=value tokens."""
    parts = line.split()
    if not parts:
        return None, [], None
    return parts[0].upper(), parts[1:], None


def parse_line(line):
    """Parse one line into a command and a case-insensitive pair map."""
    cmd, tokens, _ = tokenize(line)
    if cmd is None:
        return None, None, None
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            return cmd, None, ParseError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            return cmd, None, ParseError("SYNTAX")
        key = key.lower()
        if key in pairs:
            return cmd, None, ParseError("DUP_KEY")
        pairs[key] = value
    return cmd, pairs, None


def check_keys(pairs, allowed):
    """Reject keys that do not belong to the active command."""
    for key in pairs:
        if key not in allowed:
            raise ParseError("BAD_KEY")


def decode_int(pairs, key, minimum, maximum, required=True):
    """Decode a bounded decimal integer, rejecting signs or junk."""
    if key not in pairs:
        if required:
            raise ParseError("MISSING_ARG")
        return None
    text = pairs[key]
    body = text[1:] if text.startswith("-") else text
    if not body or not all("0" <= ch <= "9" for ch in body):
        raise ParseError("BAD_VALUE")
    value = int(text)
    if value < minimum or value > maximum:
        raise ParseError("RANGE")
    return value


def decode_id(pairs, key="id", required=True):
    """Decode a stable lowercase racer identifier."""
    if key not in pairs:
        if required:
            raise ParseError("MISSING_ARG")
        return None
    text = pairs[key]
    if not 1 <= len(text) <= MAX_ID:
        raise ParseError("BAD_ID")
    if any(ch not in ALLOWED_ID for ch in text):
        raise ParseError("BAD_ID")
    return text


def decode_enum(pairs, key, choices, code, required=True):
    """Decode an uppercase enum token against an explicit choice set."""
    if key not in pairs:
        if required:
            raise ParseError("MISSING_ARG")
        return None
    value = pairs[key].upper()
    if value not in choices:
        raise ParseError(code)
    return value
