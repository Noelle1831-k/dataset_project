"""Line tokenizer plus typed argument decoding for the backup CLI."""

VALID_MODES = ("FULL", "INCR")
ID_MAX = 24
TARGET_MAX = 32


class LexError(Exception):
    """Carries the canonical ERR code for the terminal renderer."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line into an upper-case verb and its raw argument list."""
    parts = line.strip().split()
    if not parts:
        return None
    return parts[0].upper(), parts[1:]


def _is_name(text):
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def valid_id(value):
    """Identifier rule shared by every command."""
    return _is_name(value) and len(value) <= ID_MAX


def valid_target(value):
    """Target path-ish token rule (slashes and dots, never spaces)."""
    if not value or len(value) > TARGET_MAX:
        return False
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch in "._-/")):
            return False
    return True


def decode_int(value):
    """Strict ASCII integer decode: optional sign, at most 9 digits."""
    body = value[1:] if value[:1] in "+-" else value
    if not body or len(body) > 9 or not body.isascii() or not body.isdigit():
        raise LexError("BAD_INT")
    number = int(body)
    return -number if value[:1] == "-" else number


def decode_bounded(value, low, high):
    """Decode an integer and enforce the inclusive domain window."""
    number = decode_int(value)
    if number < low or number > high:
        raise LexError("RANGE")
    return number


def split_args(raw_args):
    """Turn `k=v` tokens into a dict, rejecting malformed or duplicate keys."""
    args = {}
    for item in raw_args:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, _, value = item.partition("=")
        if not key or not value:
            raise LexError("SYNTAX")
        if not (key.isascii() and key.isalpha() and key.islower()):
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("DUP_ARG")
        args[key] = value
    return args


def check_keys(args, allowed):
    """Reject argument names the command does not understand."""
    for key in args:
        if key not in allowed:
            raise LexError("UNKNOWN_ARG")


def require(args, key):
    """Fetch a mandatory argument or raise a stable code."""
    if key not in args:
        raise LexError("MISSING_ARG")
    return args[key]
