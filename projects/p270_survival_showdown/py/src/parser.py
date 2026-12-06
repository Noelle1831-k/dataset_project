"""Strict line tokenizer and scalar validators for the arena CLI."""

KINDS = ("GRUNT", "SWARM", "BRUTE", "ELITE")
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class CmdError(Exception):
    """A recoverable protocol error that maps to one ERR code line."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a protocol line on whitespace, dropping empty fields."""
    return [part for part in line.split() if part != ""]


def split_command(line):
    """Return the verb and its argument list, or a tuple of empty strings."""
    parts = tokenize(line)
    if len(parts) == 0:
        return "", []
    return parts[0], parts[1:]


def require_arity(args, expected):
    """Enforce an exact positional argument count."""
    if len(args) != expected:
        raise CmdError("ARGS")
    return True


def parse_int(text, low, high, code="ARGS"):
    """Parse a base-10 integer inside an inclusive range."""
    if len(text) == 0:
        raise CmdError(code)
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0:
        raise CmdError(code)
    for ch in body:
        if ch < "0" or ch > "9":
            raise CmdError(code)
    value = int(text)
    if value < low or value > high:
        raise CmdError(code)
    return value


def parse_id(text):
    """Validate an entity identifier and return the raw token."""
    if len(text) == 0 or len(text) > 16:
        raise CmdError("ARGS")
    for ch in text:
        if ch not in ID_CHARS:
            raise CmdError("ARGS")
    return text


def parse_kind(text):
    """Validate an enemy kind token against the fixed roster."""
    if text not in KINDS:
        raise CmdError("KIND")
    return text


def is_known_verb(verb):
    """Tell the router whether a token is a supported command name."""
    return verb in ("INIT", "SPAWN", "ATTACK", "TICK", "UNDO", "LIST", "STATS", "QUIT")
