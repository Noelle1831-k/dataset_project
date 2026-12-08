"""Line tokenizer and strict scalar decoders for the War Command protocol."""
import re
from dataclasses import dataclass

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,16}$")
SECTOR_RE = re.compile(r"^[A-Za-z0-9_-]{1,24}$")
INT_RE = re.compile(r"^[+-]?[0-9]+$")


@dataclass
class Parsed:
    command: str
    args: dict
    error: str = ""


def parse_int(text, low, high):
    """Decode a bounded decimal integer without accepting alternate forms."""
    if text is None or INT_RE.match(text) is None:
        return None, "BAD_ARG"
    value = int(text, 10)
    if value < low or value > high:
        return None, "BAD_ARG"
    return value, ""


def valid_id(text):
    return text is not None and ID_RE.match(text) is not None


def valid_sector(text):
    return text is not None and SECTOR_RE.match(text) is not None


def parse_line(raw):
    """Split one command line into an uppercase verb and unique key/value args."""
    line = raw.strip()
    if not line:
        return None
    parts = line.split()
    command = parts[0].upper()
    if command in ("EXIT", "QUIT"):
        return Parsed(command, {})
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return Parsed(command, {}, "SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            return Parsed(command, {}, "SYNTAX")
        args[key] = value
    return Parsed(command, args)


def require_keys(parsed, required, optional=()):
    """Reject missing or unexpected keys for a command."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in parsed.args):
        return "SYNTAX"
    if any(key not in parsed.args for key in required):
        return "SYNTAX"
    return ""
