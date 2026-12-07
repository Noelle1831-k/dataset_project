"""Line-oriented token decoding for the anomaly explorer protocol."""


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def lex_line(line):
    """Split a non-empty line into an upper-case command and raw fields."""
    text = line.strip()
    if not text:
        raise LexError("SYNTAX")
    parts = text.split()
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    return command, parts[1:]


def parse_pairs(fields):
    """Decode unique key=value fields into a dictionary."""
    result = {}
    for field in fields:
        if field.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = field.split("=", 1)
        key = key.lower()
        if not key or not value or key in result:
            raise LexError("SYNTAX")
        result[key] = value
    return result


def decode_int(text, low, high):
    """Parse a bounded signed decimal integer without whitespace tricks."""
    if not text:
        raise LexError("BAD_ARG")
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        raise LexError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def decode_id(text):
    """Decode a compact identifier made of letters, digits, dash or underscore."""
    if not 1 <= len(text) <= 16:
        raise LexError("BAD_ARG")
    if not all(ch.isalnum() or ch in "-_" for ch in text):
        raise LexError("BAD_ARG")
    return text


def decode_values(text):
    """Decode a comma-separated vector of bounded non-negative values."""
    chunks = text.split(",")
    if not 1 <= len(chunks) <= 32:
        raise LexError("BAD_ARG")
    values = []
    for chunk in chunks:
        values.append(decode_int(chunk, 0, 1000000))
    return values
