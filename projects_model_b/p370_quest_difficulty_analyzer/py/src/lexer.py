"""Line tokenizer and typed command decoder for the quest engine."""

MAX_FIELDS = 8
INT_LIMIT = 1_000_000

class SyntaxErrorLine(Exception):
    """Raised when a line has an invalid token shape."""

def split_line(line):
    """Split whitespace and reject malformed key assignments."""
    text = line.strip()
    if not text:
        return []
    parts = text.split()
    if len(parts) > 16:
        raise SyntaxErrorLine("too many tokens")
    return parts

def parse_int(raw):
    """Decode a non-negative decimal integer or raise ValueError."""
    if not raw or not raw.isdigit():
        raise ValueError("integer required")
    if len(raw) > 9:
        raise ValueError("integer too long")
    value = int(raw)
    if value > INT_LIMIT:
        raise ValueError("integer out of bounds")
    return value

def parse_fields(tokens):
    """Decode key=value tokens into a string dictionary."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise SyntaxErrorLine("expected key=value")
        key, raw = token.split("=", 1)
        if not key or not key.isalpha() or not key.islower():
            raise SyntaxErrorLine("bad field key")
        if key in fields or len(fields) >= MAX_FIELDS:
            raise SyntaxErrorLine("duplicate or excess field")
        if not raw:
            raise SyntaxErrorLine("empty value")
        fields[key] = raw
    return fields

def decode_command(line):
    """Return (command, raw fields) or raise SyntaxErrorLine."""
    tokens = split_line(line)
    if not tokens:
        return "", {}
    command = tokens[0]
    if not command.isalpha() or not command.isupper():
        raise SyntaxErrorLine("command must be uppercase")
    return command, parse_fields(tokens[1:])
