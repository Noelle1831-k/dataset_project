"""Line tokenizer and strict scalar decoders for the war engine."""

BAD_SYNTAX = "BAD_SYNTAX"
BAD_TYPE = "BAD_TYPE"
BAD_RANGE = "BAD_RANGE"
BAD_ARG = "BAD_ARG"


class ProtocolError(Exception):
    """A recoverable protocol violation with a stable error code."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code
        self.detail = detail


def parse_line(line):
    """Split one input line into a command and a key/value argument map."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0]
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise ProtocolError(BAD_SYNTAX, part)
        key, value = part.split("=", 1)
        if not key or not value:
            raise ProtocolError(BAD_SYNTAX, part)
        if key in args:
            raise ProtocolError(BAD_ARG, "duplicate " + key)
        args[key] = value
    return command, args


def decode_int(value, low, high):
    """Decode a canonical decimal integer inside an inclusive range."""
    if not isinstance(value, str) or not value:
        raise ProtocolError(BAD_TYPE, "integer")
    body = value[1:] if value[0] == "-" else value
    if not body or not body.isdigit():
        raise ProtocolError(BAD_TYPE, value)
    number = int(value)
    if number < low or number > high:
        raise ProtocolError(BAD_RANGE, value)
    return number


def optional_int(args, key, default, low, high):
    """Read an optional integer argument or return its explicit default."""
    if key not in args:
        return default
    return decode_int(args[key], low, high)


def required_int(args, key, low, high):
    """Read a mandatory bounded integer argument."""
    if key not in args:
        raise ProtocolError(BAD_ARG, "missing " + key)
    return decode_int(args[key], low, high)


def text_arg(args, key, limit=16):
    """Read a mandatory compact identifier-like string argument."""
    if key not in args:
        raise ProtocolError(BAD_ARG, "missing " + key)
    value = args[key]
    if len(value) > limit or not value.replace("_", "").isalnum():
        raise ProtocolError(BAD_ARG, key)
    return value


def allow_only(args, allowed):
    """Reject any argument key outside a command's documented vocabulary."""
    for key in args:
        if key not in allowed:
            raise ProtocolError(BAD_ARG, "unknown " + key)
