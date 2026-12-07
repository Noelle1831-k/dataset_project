"""Line tokenizer and strict argument decoders for the palette CLI."""
import re

HEX_RE = re.compile(r"^#?([0-9A-Fa-f]{6})$")
ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")
INT_RE = re.compile(r"^-?[0-9]+$")


class LexError(Exception):
    """A recoverable protocol error carrying a public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_line(line):
    """Split a non-blank line into a verb and a duplicate-free argument map."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    verb = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return {"verb": verb, "args": args}


def parse_int(raw, low, high, default=None):
    """Parse a bounded decimal integer, using default only when absent."""
    if raw is None:
        if default is None:
            raise LexError("BAD_ARG")
        return default
    if not INT_RE.match(raw):
        raise LexError("BAD_ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def arg_int(args, key, low, high, default=None):
    """Read and validate one integer argument."""
    return parse_int(args.get(key), low, high, default)


def parse_hex(raw):
    """Return six uppercase hex digits, or raise BAD_ARG."""
    match = HEX_RE.match(raw or "")
    if not match:
        raise LexError("BAD_ARG")
    return match.group(1).upper()


def valid_id(value):
    """Check the canonical photo-id character and length envelope."""
    return bool(ID_RE.match(value or ""))


def valid_name(value):
    """Check the compact display-name envelope."""
    return bool(NAME_RE.match(value or ""))


def hex_rgb(code):
    """Decode a canonical six-digit color into an (r, g, b) tuple."""
    return int(code[0:2], 16), int(code[2:4], 16), int(code[4:6], 16)
