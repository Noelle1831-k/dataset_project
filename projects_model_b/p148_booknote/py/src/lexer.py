"""Token decoding and protocol guards for BookNote."""
from dataclasses import dataclass

MAX_TEXT = 120
MAX_LINE = 1600


class CommandError(Exception):
    """A recoverable protocol error carrying its public code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class ParsedLine:
    command: str
    args: dict


def tokenize(raw):
    """Split a command line into an uppercase verb and unique key=value args."""
    text = raw.strip()
    if not text or text.startswith("#"):
        return None
    if len(text) > MAX_LINE:
        raise CommandError("SYNTAX")
    parts = text.split()
    command = parts[0].upper()
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise CommandError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            raise CommandError("SYNTAX")
        args[key] = value
    if len(args) > 10:
        raise CommandError("ARG")
    return ParsedLine(command, args)


def parse_int(value):
    """Parse a bounded signed decimal integer without locale or overflow risk."""
    if not value:
        raise CommandError("ARG")
    body = value[1:] if value.startswith("-") else value
    if not body or not body.isdigit() or (len(body) > 1 and body[0] == "0"):
        raise CommandError("ARG")
    number = int(value)
    if number < -10**12 or number > 10**12:
        raise CommandError("RANGE")
    return number


def require(args, key):
    value = args.get(key)
    if value is None:
        raise CommandError("ARG")
    return value


def validate_id(value, prefix):
    """Validate a stable domain identifier such as B7 or N12."""
    if not value or len(value) > 24 or not value.startswith(prefix):
        raise CommandError("ARG")
    tail = value[1:]
    if not tail or any(ch not in "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-" for ch in tail.upper()):
        raise CommandError("ARG")
    return value.upper()


def validate_word(args, key, default=None, limit=48):
    value = args.get(key, default)
    if value is None or not 1 <= len(value) <= limit or any(ch.isspace() for ch in value):
        raise CommandError("ARG")
    return value


def within(value, low, high):
    if value < low or value > high:
        raise CommandError("RANGE")
    return value
