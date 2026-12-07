"""Line tokenizer and strict argument decoding for the NoteGraph CLI."""

MAX_TOKENS = 16
MAX_ID = 32
MAX_LABEL = 48


class CliError(Exception):
    """A recoverable command error carrying a wire error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_identifier(value, limit=MAX_ID):
    """Return True for a non-empty identifier made of safe characters."""
    if value is None or len(value) < 1 or len(value) > limit:
        return False
    return all(("A" <= ch <= "Z") or ("a" <= ch <= "z") or ch.isdigit() or ch in "_-" for ch in value)


def is_label(value):
    """Return True when a label is printable, non-empty, and bounded."""
    if value is None or len(value) < 1 or len(value) > MAX_LABEL:
        return False
    return all(("A" <= ch <= "Z") or ("a" <= ch <= "z") or ch.isdigit() or ch in "_.:-" for ch in value)


def parse_line(line):
    """Tokenize one input line into an uppercase command and key/value dict."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        raise CliError("SYNTAX")
    command = parts[0].upper()
    if any(ch < "A" or ch > "Z" for ch in command):
        raise CliError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise CliError("SYNTAX")
        key, value = token.split("=")
        key = key.lower()
        if not key or not value or any(not ("a" <= ch <= "z" or ch == "_") for ch in key):
            raise CliError("SYNTAX")
        if key in args:
            raise CliError("SYNTAX")
        args[key] = value
    return command, args


def require_args(args, allowed, required=()):
    """Reject unknown keys and ensure every required key is present."""
    for key in args:
        if key not in allowed:
            raise CliError("SYNTAX")
    for key in required:
        if key not in args:
            raise CliError("SYNTAX")


def read_int(args, key, default=None, low=None, high=None):
    """Decode a decimal integer with explicit sign and bounds checks."""
    if key not in args:
        if default is None:
            raise CliError("SYNTAX")
        return default
    text = args[key]
    if not text:
        raise CliError("BAD_ARG")
    start = 0
    if text[0] in "+-":
        start = 1
    if start == len(text) or not text[start:].isdigit():
        raise CliError("BAD_ARG")
    value = int(text, 10)
    if low is not None and value < low:
        raise CliError("BAD_ARG")
    if high is not None and value > high:
        raise CliError("BAD_ARG")
    return value


def read_enum(args, key, choices, default=None):
    """Decode one enum token, returning the default when omitted."""
    if key not in args:
        if default is None:
            raise CliError("SYNTAX")
        return default
    value = args[key].lower()
    if value not in choices:
        raise CliError("BAD_ARG")
    return value


def read_id(args, key, required=True):
    """Decode and validate an identifier argument."""
    if key not in args:
        if required:
            raise CliError("SYNTAX")
        return None
    value = args[key]
    if not is_identifier(value):
        raise CliError("BAD_ARG")
    return value


def read_label(args, key, required=True):
    """Decode and validate a label argument."""
    if key not in args:
        if required:
            raise CliError("SYNTAX")
        return None
    value = args[key]
    if not is_label(value):
        raise CliError("BAD_ARG")
    return value
