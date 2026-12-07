"""Token decoding and bounded field validation for the line protocol."""
import re

ID_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{0,31}$")
BOUNDS = {
    "modules": (1, 100000),
    "loc": (0, 10000000),
    "complexity": (1, 1000),
    "team": (1, 100000),
}
REQUIRED_FIELDS = ("modules", "loc", "complexity", "team")
FIELD_NAMES = frozenset(BOUNDS)
FILTER_NAMES = frozenset({
    "status", "min_total", "max_total", "min_team", "max_team"
})


def tokenize(line):
    """Split one protocol line on arbitrary whitespace."""
    return line.strip().split()


def decode_id(raw):
    """Validate an identifier token."""
    if raw is None or ID_PATTERN.fullmatch(raw) is None:
        return None, "INVALID_ID"
    return raw, None


def decode_uint(raw):
    """Decode a non-negative decimal integer without sign characters."""
    if raw is None or not raw.isascii() or not raw.isdigit():
        return None, "BAD_VALUE"
    value = int(raw)
    if value < 0:
        return None, "BAD_VALUE"
    return value, None


def decode_assignments(tokens):
    """Decode key=value tokens into a dictionary, rejecting duplicates."""
    fields = {}
    for token in tokens:
        if "=" not in token or token.count("=") != 1:
            return None, "BAD_SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value:
            return None, "BAD_SYNTAX"
        key = key.lower()
        if key in fields:
            return None, "DUP_FIELD"
        fields[key] = value
    return fields, None


def validate_build_fields(fields, required=False, allowed=None):
    """Check field names, required presence, and integer bounds."""
    allowed = FIELD_NAMES if allowed is None else allowed
    for key in fields:
        if key not in allowed:
            return "BAD_FIELD"
    if required:
        for key in REQUIRED_FIELDS:
            if key not in fields:
                return "MISSING_FIELD"
    for key, raw in fields.items():
        if key in BOUNDS:
            value, error = decode_uint(raw)
            if error is not None:
                return error
            low, high = BOUNDS[key]
            if value < low or value > high:
                return "BAD_VALUE"
            fields[key] = value
    return None


def validate_filter_fields(fields):
    """Validate filter keys and their typed values in place."""
    for key in fields:
        if key not in FILTER_NAMES:
            return "BAD_FIELD"
    if "status" in fields:
        if fields["status"].upper() not in ("FAST", "NORMAL", "SLOW"):
            return "BAD_VALUE"
    for key in ("min_total", "max_total", "min_team", "max_team"):
        if key in fields:
            value, error = decode_uint(fields[key])
            if error is not None:
                return error
            fields[key] = value
    return None
