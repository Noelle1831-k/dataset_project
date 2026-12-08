"""Line tokenizer and strict integer decoder for the vault protocol."""


class ParseError(Exception):
    """A recoverable protocol error carrying a canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_int_text(text):
    """Return True for an optional minus sign followed only by digits."""
    if not text:
        return False
    body = text[1:] if text[0] == "-" else text
    return bool(body) and all("0" <= ch <= "9" for ch in body)


def parse_int(text, low, high):
    """Decode one bounded integer or raise a canonical ParseError."""
    if not is_int_text(text):
        raise ParseError("TYPE")
    value = int(text)
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def valid_key(key):
    """Validate the compact lowercase key alphabet."""
    if not key or not ("a" <= key[0] <= "z"):
        return False
    return all(("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_" for ch in key)


def tokenize(line):
    """Split a nonblank line into an uppercase verb and key/value pairs."""
    fields = line.strip().split()
    if not fields:
        raise ParseError("SYNTAX")
    command = fields[0].upper()
    if not command or not command.isalpha():
        raise ParseError("SYNTAX")
    tokens = {}
    for field in fields[1:]:
        if field.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = field.split("=")
        if not valid_key(key) or not value or "=" in value:
            raise ParseError("SYNTAX")
        if key in tokens:
            raise ParseError("ARG")
        tokens[key] = value
    return command, tokens


def require_keys(tokens, required, optional=()):
    """Check the exact allowed key set and presence of required keys."""
    allowed = set(required) | set(optional)
    for key in tokens:
        if key not in allowed:
            raise ParseError("ARG")
    for key in required:
        if key not in tokens:
            raise ParseError("ARG")
    return tokens


def int_field(tokens, key, low, high):
    """Decode a required numeric field from the token map."""
    if key not in tokens:
        raise ParseError("ARG")
    return parse_int(tokens[key], low, high)
