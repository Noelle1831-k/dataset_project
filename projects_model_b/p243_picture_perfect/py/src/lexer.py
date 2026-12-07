"""Line tokenizer plus typed argument decoders and bounds validation."""
from __future__ import annotations

MAX_DIGITS = 9
UNSET = object()


class Command:
    """A parsed input line: upper-cased name, lower-cased key/value args."""

    __slots__ = ("name", "args", "raw")

    def __init__(self, name, args, raw):
        self.name = name
        self.args = args
        self.raw = raw

    def text(self, key):
        """Raw string for a key, or None when absent."""
        return self.args.get(key)


def tokenize(line):
    """Split one input line; returns Command or None for blank/malformed."""
    parts = line.strip().split()
    if not parts:
        return None
    name = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        key = key.strip().lower()
        if not key or key in args:
            return None
        args[key] = value
    return Command(name, args, line.strip())


def decode_int(text, lo, hi):
    """Strict base-10 integer inside [lo, hi]; rejects signs-plus and overflow."""
    if text is None:
        return None
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit() or len(body) > MAX_DIGITS:
        return None
    value = int(text)
    if value < lo or value > hi:
        return None
    return value


def read_int(cmd, key, lo, hi, default=UNSET):
    """Return (value, None) or (None, code) for a bounded integer argument."""
    if key not in cmd.args:
        if default is UNSET:
            return None, "MISSING_ARG"
        return default, None
    value = decode_int(cmd.args[key], lo, hi)
    if value is None:
        return None, "BAD_ARG"
    return value, None


def read_choice(cmd, key, allowed, default=UNSET):
    """Return (token, None) or (None, code) for an enumerated argument."""
    if key not in cmd.args:
        if default is UNSET:
            return None, "MISSING_ARG"
        return default, None
    token = cmd.args[key].lower()
    if token not in allowed:
        return None, "BAD_ARG"
    return token, None


def read_edges(cmd, key):
    """Decode `a,b,c,d` edge quartet with every code in 0..9."""
    if key not in cmd.args:
        return None, "MISSING_ARG"
    fields = cmd.args[key].split(",")
    if len(fields) != 4:
        return None, "BAD_ARG"
    codes = []
    for field in fields:
        value = decode_int(field, 0, 9)
        if value is None:
            return None, "BAD_ARG"
        codes.append(value)
    return tuple(codes), None


def stray_key(cmd, allowed):
    """True when the command carries a key outside its declared argument set."""
    for key in cmd.args:
        if key not in allowed:
            return True
    return False
