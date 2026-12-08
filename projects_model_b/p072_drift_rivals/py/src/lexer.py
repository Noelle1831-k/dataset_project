"""Line tokenization and typed argument decoding for Drift Rivals."""

import re


class CommandError(Exception):
    """A recoverable command error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


_IDENT = re.compile(r"[A-Za-z0-9_-]{1,16}")
_KEY = re.compile(r"[a-z][a-z0-9_]{0,15}")


def split_command(line):
    """Split a command line into an upper-case verb and key/value options."""
    parts = line.split()
    if not parts:
        raise CommandError("EMPTY")
    command = parts[0].upper()
    if not re.fullmatch(r"[A-Z][A-Z0-9_]{0,15}", command):
        raise CommandError("SYNTAX")
    options = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise CommandError("SYNTAX")
        key, value = token.split("=", 1)
        if not _KEY.fullmatch(key) or not value:
            raise CommandError("SYNTAX")
        if key in options:
            raise CommandError("ARG")
        options[key] = value
    return command, options


def parse_int(raw, low, high):
    """Decode a strict decimal integer and enforce an inclusive range."""
    body = raw[1:] if raw[:1] in ("+", "-") else raw
    if not body or not body.isdigit():
        raise CommandError("ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise CommandError("RANGE")
    return value


def parse_flag(raw):
    """Decode the domain's explicit 0/1 boolean representation."""
    value = parse_int(raw, 0, 1)
    return value == 1


def identifier(raw):
    """Return a validated identifier or raise a stable syntax error."""
    if not _IDENT.fullmatch(raw):
        raise CommandError("ARG")
    return raw


def require(options, keys):
    """Require an exact option set, rejecting missing and unknown keys."""
    if set(options) != set(keys):
        raise CommandError("ARG")
