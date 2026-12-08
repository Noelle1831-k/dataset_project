"""Line tokenizer and typed field decoders for the planner protocol."""
import re

KEY_PATTERN = re.compile(r"^[a-z][a-z0-9_]{0,11}$")
VALUE_PATTERN = re.compile(r"^-?[A-Za-z0-9_]{1,31}$")
MAX_PAIRS = 7


def parse_line(line):
    """Return (command, fields, error) for one non-blank protocol line."""
    parts = line.strip().split()
    if not parts:
        return "", {}, "BLANK"
    command = parts[0]
    if not command.isalpha() or not command.isupper():
        return "", {}, "SYNTAX"
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            return "", {}, "SYNTAX"
        key, value = token.split("=", 1)
        if not KEY_PATTERN.match(key) or not VALUE_PATTERN.match(value):
            return "", {}, "SYNTAX"
        if key in fields or len(fields) >= MAX_PAIRS:
            return "", {}, "SYNTAX"
        fields[key] = value
    return command, fields, None


def require_fields(fields, required, optional=()):
    """Validate exact allowed keys and presence of every required key."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in fields):
        return "ARG"
    if any(key not in fields for key in required):
        return "ARG"
    return None


def decode_int(fields, key, low, high):
    """Decode a bounded decimal integer, returning (value, error)."""
    raw = fields.get(key)
    if raw is None:
        return None, "ARG"
    if len(raw) > 9 or not raw.isdigit():
        return None, "ARG"
    value = int(raw)
    if value < low or value > high:
        return None, "ARG"
    return value, None


def decode_enum(fields, key, choices):
    """Decode one exact case-sensitive enum token."""
    raw = fields.get(key)
    if raw is None or raw not in choices:
        return None, "ARG"
    return raw, None
