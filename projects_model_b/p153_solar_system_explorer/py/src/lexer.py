"""Tokenization and scalar validation for the solar-system line protocol."""

import re

MAX_ARGS = 16
MAX_LINE = 512
KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")
CMD_RE = re.compile(r"^[A-Z][A-Z0-9_]*$")


class CliError(Exception):
    """A recoverable protocol error carrying a canonical ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(raw):
    """Split one command line into a command and a key/value dictionary."""
    line = raw.strip()
    if not line:
        return None, {}
    if len(line) > MAX_LINE:
        raise CliError("ERR ARG")
    tokens = line.split()
    command = tokens[0]
    if not CMD_RE.match(command):
        raise CliError("ERR SYNTAX")
    args = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise CliError("ERR SYNTAX")
        key, value = token.split("=", 1)
        if not KEY_RE.match(key) or not value:
            raise CliError("ERR SYNTAX")
        if key in args:
            raise CliError("ERR DUPLICATE")
        if len(args) >= MAX_ARGS:
            raise CliError("ERR ARG")
        args[key] = value
    return command, args


def parse_int(text, low=0, high=10_000_000_000):
    """Parse a canonical decimal non-negative integer within inclusive bounds."""
    if not text or not text.isdigit():
        raise CliError("ERR ARG")
    value = int(text, 10)
    if value < low or value > high:
        raise CliError("ERR ARG")
    return value


def require(args, key):
    """Return a required argument or raise a stable argument error."""
    value = args.get(key)
    if value is None:
        raise CliError("ERR ARG")
    return value


def reject_unknown(args, allowed):
    """Reject keys outside a command's declared vocabulary."""
    for key in args:
        if key not in allowed:
            raise CliError("ERR ARG")
