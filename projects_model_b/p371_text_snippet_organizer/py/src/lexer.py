"""Line tokenizer and primitive decoders for the snippet protocol."""

import re


class CommandError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")
TEXT_RE = re.compile(r"^[\x21-\x7e]+$")
COMMAND_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]*$")
INT_RE = re.compile(r"^[0-9]+$")


def parse_line(line):
    """Split a non-empty line into an uppercase command and argument map."""
    tokens = line.split()
    command = tokens[0]
    if not COMMAND_RE.fullmatch(command):
        raise CommandError("SYNTAX")
    args = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise CommandError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or not KEY_RE.fullmatch(key):
            raise CommandError("SYNTAX")
        if key in args:
            raise CommandError("ARG")
        args[key] = value
    return command.upper(), args


def parse_int(args, key, default, low, high):
    """Decode a non-negative decimal integer with inclusive bounds."""
    if key not in args:
        return default
    raw = args[key]
    if not INT_RE.fullmatch(raw):
        raise CommandError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise CommandError("ARG")
    return value


def require_keys(args, required, optional=()):
    """Enforce an exact command attribute vocabulary."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in args):
        raise CommandError("ARG")
    if any(key not in args for key in required):
        raise CommandError("ARG")


def token_text(value, low, high):
    """Validate an ASCII token used for titles, bodies and descriptions."""
    if len(value) < low or len(value) > high or not TEXT_RE.fullmatch(value):
        raise CommandError("ARG")
    return value
