"""Strict line tokenizer and typed field decoders for NoteHub."""
import re

MAX_LINE = 512
MAX_FIELDS = 12
INT_PATTERN = re.compile(r"^-?[0-9]+$")
TEXT_PATTERN = re.compile(r"^[A-Za-z0-9_.:-]+$")


def tokenize(line):
    """Split a physical line, rejecting blank or oversized input."""
    text = line.strip()
    if not text or len(text) > MAX_LINE:
        return None
    return text.split()


def decode_int(raw):
    """Decode a strict base-10 integer within JavaScript-safe bounds."""
    if raw is None or INT_PATTERN.match(raw) is None:
        return None
    value = int(raw)
    if value < -(1 << 53) + 1 or value > (1 << 53) - 1:
        return None
    return value


def parse_line(line):
    """Parse command and unique key=value fields into a result dictionary."""
    tokens = tokenize(line)
    if tokens is None:
        return {"ok": False, "code": "SYNTAX"}
    if len(tokens) - 1 > MAX_FIELDS:
        return {"ok": False, "code": "ARG"}
    fields = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return {"ok": False, "code": "SYNTAX"}
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return {"ok": False, "code": "ARG"}
        fields[key] = value
    return {"ok": True, "command": tokens[0], "fields": fields}


def check_keys(fields, allowed):
    """Reject any field outside a command's allow-list."""
    for key in fields:
        if key not in allowed:
            return False
    return True


def int_field(fields, name, minimum, maximum, required=True, default=0):
    """Read and bounds-check one integer field."""
    if name not in fields:
        if required:
            return {"ok": False, "code": "ARG"}
        return {"ok": True, "value": default}
    value = decode_int(fields[name])
    if value is None:
        return {"ok": False, "code": "ARG"}
    if value < minimum or value > maximum:
        return {"ok": False, "code": "RANGE"}
    return {"ok": True, "value": value}


def text_field(fields, name, required=True, default=""):
    """Read a token restricted to the documented character alphabet."""
    if name not in fields:
        if required:
            return {"ok": False, "code": "ARG"}
        return {"ok": True, "value": default}
    value = fields[name]
    if len(value) > 32 or TEXT_PATTERN.match(value) is None:
        return {"ok": False, "code": "ARG"}
    return {"ok": True, "value": value}
