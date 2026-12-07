"""Line tokenization and primitive validation for the puzzle CLI."""


class InputError(Exception):
    """A recoverable command error carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ParsedLine:
    """A command word plus its unique lower-case key/value arguments."""

    def __init__(self, command, args):
        self.command = command
        self.args = args


def parse_line(text):
    """Tokenize one input line, returning None for blank or comment lines."""
    stripped = text.strip()
    if not stripped or stripped.startswith("#"):
        return None
    parts = stripped.split()
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise InputError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            raise InputError("SYNTAX")
        if not key.replace("_", "").isalnum():
            raise InputError("SYNTAX")
        args[key] = value
    return ParsedLine(command, args)


def require_exact(args, required):
    """Reject both missing and surplus keys for a fixed-shape command."""
    if len(args) != len(required):
        raise InputError("SYNTAX")
    for key in required:
        if key not in args:
            raise InputError("SYNTAX")


def reject_args(args):
    """Reject arguments on a command that takes none."""
    if args:
        raise InputError("SYNTAX")


def parse_int(text, low, high):
    """Parse a strict decimal integer and enforce inclusive bounds."""
    if not text or len(text) > 12:
        raise InputError("SYNTAX")
    start = 1 if text[0] in "+-" else 0
    if start == len(text) or not text[start:].isdigit():
        raise InputError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise InputError("BOUNDS")
    return value


def int_arg(args, key, low, high):
    """Read and validate an integer argument."""
    if key not in args:
        raise InputError("SYNTAX")
    return parse_int(args[key], low, high)


def valid_id(text):
    """Check the small portable identifier alphabet and length."""
    if not text or len(text) > 16:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def id_arg(args, key="id"):
    """Read an identifier argument."""
    value = args.get(key)
    if value is None or not valid_id(value):
        raise InputError("BOUNDS")
    return value


def parse_kind(text):
    """Normalize a piece kind or raise a bounds error."""
    kind = text.upper()
    if kind not in ("TILE", "BONUS", "TRAP"):
        raise InputError("BOUNDS")
    return kind


def parse_status(text):
    """Normalize a query status selector."""
    status = text.upper()
    if status not in ("STAGED", "PLAYED", "ANY"):
        raise InputError("BOUNDS")
    return status
