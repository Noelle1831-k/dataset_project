"""Line tokenization and typed scalar decoding for the caption CLI."""

import re

MAX_LINE = 512
MAX_TOKENS = 14
_INT_RE = re.compile(r"^-?[0-9]+$")
_ID_RE = re.compile(r"^[A-Za-z0-9_-]+$")
_LANG_RE = re.compile(r"^[A-Z]{2,4}$")
_KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")
_COMMAND_RE = re.compile(r"^[A-Z]+$")


class InputError(Exception):
    """Carries a stable public error code through the command layers."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(value, low, high):
    """Decode a bounded base-10 integer without platform overflow."""
    if not _INT_RE.match(value) or len(value) > 12:
        raise InputError("ARG")
    number = int(value, 10)
    if number < low or number > high:
        raise InputError("ARG")
    return number


def decode_id(value):
    """Validate a track identifier used as a repository key."""
    if not 1 <= len(value) <= 24 or not _ID_RE.match(value):
        raise InputError("ARG")
    return value


def decode_lang(value):
    """Validate a compact uppercase language code."""
    if not _LANG_RE.match(value):
        raise InputError("ARG")
    return value


def decode_text(value):
    """Validate a printable, whitespace-free caption token."""
    if not 1 <= len(value) <= 48:
        raise InputError("ARG")
    for char in value:
        if ord(char) < 33 or ord(char) > 126:
            raise InputError("ARG")
    return value


def decode_choice(value, choices):
    """Return value only when it appears in a fixed vocabulary."""
    if value not in choices:
        raise InputError("ARG")
    return value


def parse_line(raw):
    """Turn one physical line into a command and lowercase key map."""
    line = raw.strip()
    if not line:
        return None
    if len(line) > MAX_LINE:
        raise InputError("SYNTAX")
    tokens = line.split()
    if len(tokens) > MAX_TOKENS:
        raise InputError("SYNTAX")
    command = tokens[0]
    if not _COMMAND_RE.match(command):
        raise InputError("SYNTAX")
    pairs = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise InputError("SYNTAX")
        key, value = token.split("=", 1)
        if not _KEY_RE.match(key) or value == "" or key in pairs:
            raise InputError("SYNTAX")
        pairs[key] = value
    return command, pairs
