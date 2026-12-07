"""Line tokenizer: verbs, key=value fields and bounded integer decoding."""

MAX_TOKENS = 12
INT_DIGITS = 12


class TokenError(ValueError):
    """Raised when a protocol line cannot be decoded into a command."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_verb(line):
    """Return (verb, remaining tokens) for a stripped protocol line."""
    text = line.strip()
    if not text:
        raise TokenError("EMPTY")
    parts = text.split()
    verb = parts[0].upper()
    if not verb.isalpha() or not verb.isascii():
        raise TokenError("SYNTAX")
    if len(parts) > MAX_TOKENS:
        raise TokenError("SYNTAX")
    return verb, parts[1:]


def parse_pairs(tokens):
    """Decode `key=value` tokens into a lower-cased dict, rejecting junk."""
    fields = {}
    for item in tokens:
        if item.count("=") != 1:
            raise TokenError("SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value:
            raise TokenError("SYNTAX")
        key = key.lower()
        if not key.isascii() or not all(ch.isalnum() or ch == "_" for ch in key):
            raise TokenError("SYNTAX")
        if key in fields:
            raise TokenError("SYNTAX")
        fields[key] = value
    return fields


def decode_int(text, low, high):
    """Decode a signed decimal literal and enforce the inclusive bounds."""
    raw = text.strip()
    sign = 1
    if raw[:1] == "+":
        raw = raw[1:]
    elif raw[:1] == "-":
        sign = -1
        raw = raw[1:]
    if not raw or not raw.isascii() or not raw.isdigit():
        raise TokenError("BAD_ARG")
    if len(raw) > INT_DIGITS:
        raise TokenError("RANGE")
    value = sign * int(raw)
    if value < low or value > high:
        raise TokenError("RANGE")
    return value


def require(fields, key):
    """Fetch a mandatory field or report a bad argument."""
    if key not in fields:
        raise TokenError("BAD_ARG")
    return fields[key]


def require_choice(fields, key, options):
    """Fetch a mandatory field and upper-case it inside a closed vocabulary."""
    value = require(fields, key).upper()
    if value not in options:
        raise TokenError("BAD_ARG")
    return value
