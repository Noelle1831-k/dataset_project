"""Line tokenization and strict scalar decoding."""
import re

MAX_NAME = 16
INT_RE = re.compile(r"^[0-9]+$")
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def parse_int(raw, low, high):
    """Decode a bounded non-negative integer or return None."""
    if raw is None or INT_RE.fullmatch(raw) is None:
        return None
    value = int(raw, 10)
    if value < low or value > high:
        return None
    return value


def valid_name(raw):
    """Validate a compact identifier/category token."""
    if raw is None or len(raw) < 1 or len(raw) > MAX_NAME:
        return False
    return all(ch in NAME_CHARS for ch in raw)


def tokenize(line):
    """Split `CMD k=v ...` into an upper-case command and ordered fields."""
    bits = line.strip().split()
    if not bits:
        return None, {}, None
    command = bits[0].upper()
    fields = {}
    for bit in bits[1:]:
        if bit.count("=") != 1:
            return None, {}, "SYNTAX"
        key, value = bit.split("=", 1)
        if not key or not value or key in fields:
            return None, {}, "SYNTAX"
        fields[key] = value
    return command, fields, None


def decode_id(fields):
    """Return a valid id from a field map, or an ERR code."""
    value = fields.get("id")
    if not valid_name(value):
        return None, "ARG"
    return value, None


def decode_category(fields):
    """Return a valid category from a field map, or an ERR code."""
    value = fields.get("cat")
    if not valid_name(value):
        return None, "ARG"
    return value, None
