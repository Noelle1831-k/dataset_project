"""Line tokenizer and strict typed argument decoders."""
import re

MAX_TOKENS = 12
_INT_RE = re.compile(r"-?[0-9]+")
_ID_RE = re.compile(r"[A-Za-z][A-Za-z0-9_]{1,15}")


def parse_line(line):
    """Split one command line into an uppercase verb and lowercase key map."""
    text = line.strip()
    if not text:
        return None, {}, None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        return None, {}, "ERR SYNTAX"
    verb = parts[0].upper()
    if "=" in verb or not verb.isalpha():
        return None, {}, "ERR SYNTAX"
    args = {}
    for token in parts[1:]:
        if "=" not in token or token.count("=") != 1:
            return None, {}, "ERR SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            return None, {}, "ERR SYNTAX"
        args[key] = value
    return verb, args, None


def ensure_keys(args, allowed):
    """Reject unknown keys while leaving missing-key checks to readers."""
    for key in args:
        if key not in allowed:
            return "ERR SYNTAX"
    return None


def read_text(args, key, required=True, default=None):
    """Read a non-empty literal token."""
    if key not in args:
        return (default, "ERR ARG") if required else (default, None)
    value = args[key]
    return (value, None) if value else (default, "ERR ARG")


def read_int(args, key, low, high, required=True, default=None):
    """Read a bounded base-10 integer without float conversion."""
    if key not in args:
        return (default, "ERR ARG") if required else (default, None)
    raw = args[key]
    if not _INT_RE.fullmatch(raw):
        return None, "ERR ARG"
    value = int(raw, 10)
    if value < low or value > high:
        return None, "ERR ARG"
    return value, None


def read_enum(args, key, choices, required=True, default=None):
    """Read an uppercase enum value from a closed set."""
    if key not in args:
        return (default, "ERR ARG") if required else (default, None)
    value = args[key].upper()
    if value not in choices:
        return None, "ERR ARG"
    return value, None


def read_callsign(args, key="unit"):
    """Normalize and validate a battlefield callsign."""
    if key not in args:
        return None, "ERR ARG"
    raw = args[key]
    if not _ID_RE.fullmatch(raw):
        return None, "ERR ARG"
    return raw.upper(), None
