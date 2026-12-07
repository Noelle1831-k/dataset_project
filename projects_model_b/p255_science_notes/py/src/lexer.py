"""Strict line tokenizer and primitive argument decoders."""
import re

COMMANDS = {"CREATE", "NOTE", "UPDATE", "REMOVE", "ROLLBACK", "QUERY"}
STOP_WORDS = {"EXIT", "QUIT", "EOF"}
INT_RE = re.compile(r"[0-9]+")
TOKEN_RE = re.compile(r"[A-Za-z][A-Za-z0-9_-]{0,23}")


class InputFault(Exception):
    """A recoverable input problem carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Return (command, argument dict), rejecting malformed key=value syntax."""
    parts = line.strip().split()
    if not parts:
        return "", {}
    command = parts[0]
    if command in STOP_WORDS:
        if len(parts) > 1:
            raise InputFault("BAD_ARG")
        return command, {}
    if command not in COMMANDS:
        raise InputFault("SYNTAX")
    args = {}
    for item in parts[1:]:
        if item.count("=") != 1:
            raise InputFault("SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value or key in args:
            raise InputFault("SYNTAX")
        args[key] = value
    return command, args


def allow(args, *keys):
    """Reject unknown keys for a command."""
    for key in args:
        if key not in keys:
            raise InputFault("BAD_ARG")


def require(args, key):
    """Fetch a required argument."""
    if key not in args:
        raise InputFault("BAD_ARG")
    return args[key]


def as_int(args, key, default, low, high):
    """Decode a bounded non-negative integer, preserving strict decimal text."""
    raw = args.get(key)
    if raw is None:
        if default is None:
            raise InputFault("BAD_ARG")
        return default
    if not INT_RE.fullmatch(raw):
        raise InputFault("BAD_ARG")
    value = int(raw)
    if value < low or value > high:
        raise InputFault("RANGE")
    return value


def as_enum(args, key, allowed, default=None):
    """Decode an enumerated token."""
    raw = args.get(key, default)
    if raw is None or raw not in allowed:
        raise InputFault("BAD_ARG")
    return raw


def as_token(args, key, default=None):
    """Decode one domain word token."""
    raw = args.get(key, default)
    if raw is None or not TOKEN_RE.fullmatch(raw):
        raise InputFault("BAD_ARG")
    return raw
