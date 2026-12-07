"""Line tokenization and strict primitive decoders."""

MAX_ARGS = 12
MAX_VALUE = 96


class EngineError(Exception):
    """A recoverable protocol or domain failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Return (command, args) or (None, {}) for a blank line."""
    text = line.strip()
    if not text:
        return None, {}
    parts = text.split()
    if len(parts) > MAX_ARGS + 1:
        raise EngineError("SYNTAX")
    command = parts[0].upper()
    if not command.isalpha():
        raise EngineError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise EngineError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or len(value) > MAX_VALUE:
            raise EngineError("SYNTAX")
        key = key.lower()
        if key in args:
            raise EngineError("SYNTAX")
        args[key] = value
    return command, args


def parse_int(text, low, high):
    """Parse a strict base-10 integer inside inclusive bounds."""
    if not text or len(text) > 12:
        raise EngineError("BAD_ARG")
    start = 0
    if text[0] in "+-":
        start = 1
    if start == len(text):
        raise EngineError("BAD_ARG")
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            raise EngineError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise EngineError("BAD_ARG")
    return value


def require_args(args, required):
    """Verify every required argument is present."""
    for key in required:
        if key not in args:
            raise EngineError("BAD_ARG")


def reject_unknown(args, allowed):
    """Reject keys outside the command grammar."""
    for key in args:
        if key not in allowed:
            raise EngineError("UNKNOWN_ARG")
