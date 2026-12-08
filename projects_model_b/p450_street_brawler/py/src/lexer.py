"""Line tokenizer, key=value decoding and strict scalar validators."""
import re

ID_RE = re.compile(r"^[a-z0-9_]{1,12}$")
KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")


class CommandError(Exception):
    """Protocol failure carrying a stable error code."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


class ParsedLine:
    """A normalized command and its decoded arguments."""

    def __init__(self, command, args):
        self.command = command
        self.args = args


def tokenize_line(raw):
    """Return ParsedLine, or None for a blank/comment line."""
    text = raw.strip()
    if not text or text.startswith("#"):
        return None
    parts = text.split()
    command = parts[0].upper()
    if not command.isalpha():
        raise CommandError("BAD_ARG", "command")
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise CommandError("BAD_ARG", "pair")
        key, value = part.split("=", 1)
        if not KEY_RE.match(key) or not value:
            raise CommandError("BAD_ARG", "pair")
        if key in args:
            raise CommandError("BAD_ARG", "duplicate_key")
        args[key] = value
    return ParsedLine(command, args)


def require_keys(args, allowed, required=()):
    """Reject unsupported keys and enforce required ones."""
    for key in args:
        if key not in allowed:
            raise CommandError("BAD_ARG", "unknown_key")
    for key in required:
        if key not in args:
            raise CommandError("BAD_ARG", "missing_key")


def parse_int(value, low, high, label="value"):
    """Strict decimal integer parser with an inclusive range check."""
    if not re.fullmatch(r"[+-]?[0-9]+", value):
        raise CommandError("BAD_ARG", label)
    number = int(value, 10)
    if number < low or number > high:
        raise CommandError("BAD_ARG", label)
    return number


def arg_int(args, key, low, high, default=None):
    """Read an optional integer argument, applying a default when absent."""
    if key not in args:
        if default is None:
            raise CommandError("BAD_ARG", "missing_" + key)
        return default
    return parse_int(args[key], low, high, key)


def arg_text(args, key, default=None):
    """Read a required textual argument."""
    if key not in args:
        if default is None:
            raise CommandError("BAD_ARG", "missing_" + key)
        return default
    return args[key]


def valid_id(value):
    """Accept compact lowercase arena identifiers."""
    return bool(ID_RE.match(value))
