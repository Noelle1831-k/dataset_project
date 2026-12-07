"""Line tokenizer and strict value decoders for the TimeMaster protocol."""
import re

INT_PATTERN = re.compile(r"^-?[0-9]+$")
ID_PATTERN = re.compile(r"^[A-Za-z0-9_]{1,12}$")


class ParsedLine:
    """A tokenized command line: verb, decoded key/values, optional error code."""

    __slots__ = ("cmd", "args", "error")

    def __init__(self, cmd, args, error):
        self.cmd = cmd
        self.args = args
        self.error = error

    @property
    def ok(self):
        return self.error is None


def make_error(code):
    """Wrap a protocol error code in a ParsedLine."""
    return ParsedLine("", {}, code)


def decode_int(text):
    """Decode a strict decimal literal; return None when malformed."""
    if not INT_PATTERN.match(text):
        return None
    return int(text)


def is_valid_id(text):
    """Identifiers are 1..12 alphanumerics or underscores."""
    return bool(ID_PATTERN.match(text))


def require_keys(args, keys):
    """Return the first missing key in `keys`, or None when all are present."""
    for key in keys:
        if key not in args:
            return key
    return None


def reject_unknown(args, allowed):
    """True when the argument map holds a key outside the allow-list."""
    for key in args:
        if key not in allowed:
            return True
    return False


def tokenize(line):
    """Split one protocol line into an upper-case verb and unique key/value args."""
    parts = line.split()
    if not parts:
        return ParsedLine("", {}, None)
    cmd = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return make_error("ARG_SYNTAX")
        key, value = token.split("=")
        key = key.lower()
        if not key or not value or key in args:
            return make_error("ARG_SYNTAX")
        args[key] = value
    return ParsedLine(cmd, args, None)
