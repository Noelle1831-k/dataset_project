"""Line tokenizer and typed primitive decoders for the art ledger."""
import re

MAX_TOKENS = 24
INT_RE = re.compile(r"-?[0-9]+")
ID_RE = re.compile(r"[A-Z0-9_]{1,16}")


def decode_int(raw):
    """Decode a strict base-10 integer or return None."""
    if raw is None or not INT_RE.fullmatch(raw):
        return None
    try:
        return int(raw)
    except ValueError:
        return None


def decode_label(raw):
    """Normalize a kind, status, or command label."""
    if raw is None:
        return None
    text = raw.upper()
    return text if text else None


def validate_id(raw):
    """Normalize and validate an asset identifier."""
    if raw is None:
        return None
    text = raw.upper()
    return text if ID_RE.fullmatch(text) else None


def parse_line(line):
    """Return (command, fields) or None for a malformed or blank line."""
    text = line.strip()
    if not text or len(text) > 512:
        return None
    parts = text.split()
    if not parts or len(parts) > MAX_TOKENS:
        return None
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1 or token.startswith("="):
            return None
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in fields:
            return None
        fields[key] = value
    return command, fields


def int_field(fields, key, default, low, high):
    """Read a bounded integer field; return default when it is absent."""
    if key not in fields:
        return default
    value = decode_int(fields[key])
    if value is None or value < low or value > high:
        raise ValueError("BAD_ARG")
    return value
