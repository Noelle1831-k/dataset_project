"""Line tokenizer and primitive decoders for the stargazer protocol."""

class ParseError(Exception):
    """A protocol error with a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_int_text(text):
    """Return True for an optional sign followed by one or more digits."""
    if not text:
        return False
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return False
    return all("0" <= ch <= "9" for ch in text[start:])


def parse_int(text, low, high):
    """Decode a bounded decimal integer or raise ParseError."""
    if not is_int_text(text):
        raise ParseError("BAD_VALUE")
    value = int(text)
    if value < low or value > high:
        raise ParseError("BAD_VALUE")
    return value


def parse_id(text):
    """Validate an identifier while preserving its original case."""
    if not text or len(text) > 16:
        raise ParseError("BAD_ID")
    allowed = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_")
    if all(ch in allowed for ch in text):
        return text
    raise ParseError("BAD_ID")


def parse_name(text, allow_dash=False, max_len=20):
    """Validate and uppercase a domain name token."""
    if not text or len(text) > max_len:
        raise ParseError("BAD_ID" if max_len == 16 else "BAD_VALUE")
    allowed = set("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")
    if allow_dash:
        allowed.add("-")
    upper = text.upper()
    if all(ch in allowed for ch in upper):
        return upper
    raise ParseError("BAD_ID" if max_len == 16 else "BAD_VALUE")


def tokenize(line):
    """Split a protocol line, preserving no quote semantics."""
    return line.strip().split()


def split_pair(token):
    """Split exactly one key=value assignment."""
    if "=" not in token:
        raise ParseError("SYNTAX")
    key, value = token.split("=", 1)
    if not key or not value:
        raise ParseError("SYNTAX")
    return key.lower(), value
