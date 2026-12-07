"""Line-protocol tokenizer, lexical validation, and integer decoding."""

MAX_TOKENS = 10
MAX_KEY = 15
MAX_VALUE = 79


class ProtocolError(Exception):
    """Protocol failure carrying a stable public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_value_char(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch in "_-.:"


def parse_line(raw):
    """Return (uppercase command, argument dict), or None for a blank line."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        raise ProtocolError("SYNTAX")
    command = parts[0]
    if len(command) > MAX_KEY or not command.isascii() or not command.isalpha():
        raise ProtocolError("SYNTAX")
    args = {}
    for item in parts[1:]:
        if "=" not in item:
            raise ProtocolError("SYNTAX")
        key, value = item.split("=", 1)
        if not key or len(key) > MAX_KEY or not key.isascii() or not key.isalpha():
            raise ProtocolError("SYNTAX")
        if not value or len(value) > MAX_VALUE:
            raise ProtocolError("SYNTAX")
        if not all(_is_value_char(ch) for ch in value):
            raise ProtocolError("SYNTAX")
        if key in args:
            raise ProtocolError("SYNTAX")
        args[key] = value
    return command.upper(), args


def require(args, key):
    """Fetch a required argument or raise ERR ARG."""
    value = args.get(key)
    if value is None:
        raise ProtocolError("ARG")
    return value


def parse_int(text, low, high):
    """Decode a canonical decimal integer inside inclusive bounds."""
    sign = 1
    body = text
    if text.startswith("-"):
        sign = -1
        body = text[1:]
    if not body or not all("0" <= ch <= "9" for ch in body):
        raise ProtocolError("RANGE")
    value = sign * int(body, 10)
    if value < low or value > high:
        raise ProtocolError("RANGE")
    return value


def parse_choice(text, choices, code="ARG"):
    """Match one canonical token from a fixed set."""
    if text not in choices:
        raise ProtocolError(code)
    return text
