"""Line tokenizer and integer-first token decoders for the collage protocol."""

MAX_TOKENS = 24
MAX_INT = 1_000_000_000


class ParseError(Exception):
    """Protocol failure carrying a canonical error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split a physical line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(raw, low=None, high=None):
    """Decode an ASCII base-10 integer without locale or overflow surprises."""
    if not isinstance(raw, str) or raw == "":
        raise ParseError("SYNTAX")
    start = 1 if raw[0] == "-" else 0
    if start == len(raw):
        raise ParseError("SYNTAX")
    value = 0
    for ch in raw[start:]:
        if ch < "0" or ch > "9":
            raise ParseError("SYNTAX")
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_INT:
            raise ParseError("RANGE")
    if raw[0] == "-":
        value = -value
    if low is not None and value < low:
        raise ParseError("RANGE")
    if high is not None and value > high:
        raise ParseError("RANGE")
    return value


def parse_ident(raw):
    """Validate a compact ASCII identifier used for templates and photos."""
    if raw is None or not (1 <= len(raw) <= 24):
        raise ParseError("BAD_ARG")
    for ch in raw:
        alpha = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        digit = "0" <= ch <= "9"
        if not (alpha or digit or ch in "_-"):
            raise ParseError("BAD_ARG")
    return raw


def parse_pair(raw, low, high):
    """Decode a `WxH` pair with the same bounds for both components."""
    if not isinstance(raw, str) or raw.count("x") != 1:
        raise ParseError("SYNTAX")
    left, right = raw.split("x")
    return parse_int(left, low, high), parse_int(right, low, high)


def parse_line(line):
    """Return `(COMMAND, fields)` or `(None, {})` for a blank line."""
    parts = split_line(line)
    if not parts:
        return None, {}
    if len(parts) > MAX_TOKENS:
        raise ParseError("SYNTAX")
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            raise ParseError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key in fields:
            raise ParseError("SYNTAX")
        fields[key] = value
    return command, fields


def require_exact(fields, required, optional=()):
    """Enforce an exact field vocabulary for one command."""
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise ParseError("SYNTAX")
    for key in required:
        if key not in fields:
            raise ParseError("SYNTAX")
