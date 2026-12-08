"""Line tokenizer and strict scalar decoders for the TimeMaster protocol."""

from dataclasses import dataclass


class ParseFault(Exception):
    """Raised when a line cannot be decoded as a command."""

    def __init__(self, code="SYNTAX"):
        super().__init__(code)
        self.code = code


@dataclass(frozen=True)
class Command:
    verb: str
    args: dict


def decode_int(text):
    """Decode one bounded decimal integer without float conversion."""
    if not text:
        raise ParseFault("ARG")
    sign = 1
    body = text
    if body[0] in "+-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body or not body.isdigit():
        raise ParseFault("ARG")
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            raise ParseFault("ARG")
    return sign * value


def parse_line(raw):
    """Split a raw line into an uppercase verb and unique key/value pairs."""
    line = raw.strip()
    if not line:
        return None
    parts = line.split()
    if len(parts) > 9:
        raise ParseFault("SYNTAX")
    verb = parts[0]
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise ParseFault("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            raise ParseFault("ARG")
        args[key] = value
    return Command(verb, args)


def require_keys(args, allowed, required=()):
    """Validate the exact allowed key set and required keys."""
    for key in args:
        if key not in allowed:
            raise ParseFault("ARG")
    for key in required:
        if key not in args:
            raise ParseFault("ARG")
