"""Line tokenizer, key validation, and typed scalar decoders."""
from domain import CityError, TEXT_CHARS

MAX_FIELDS = 12
MAX_COMMAND = 16


def is_key(text):
    """Return true for a lowercase protocol field name."""
    if not text or len(text) > 14 or text[0] == "_":
        return False
    for ch in text:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def is_value(text):
    """Return true for a compact token value."""
    if not text or len(text) > 24:
        return False
    for ch in text:
        if ch not in TEXT_CHARS:
            return False
    return True


def parse_line(line):
    """Split a non-blank line into a command and unique key/value map."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0]
    if len(command) > MAX_COMMAND or not command.isalpha() or command != command.upper():
        raise CityError("SYNTAX")
    if len(parts) > MAX_FIELDS + 1:
        raise CityError("SYNTAX")
    params = {}
    for part in parts[1:]:
        if "=" not in part:
            raise CityError("SYNTAX")
        key, value = part.split("=", 1)
        if not is_key(key) or not is_value(value) or key in params:
            raise CityError("SYNTAX")
        params[key] = value
    return command, params


def ensure_keys(params, allowed):
    """Reject fields outside a command's accepted schema."""
    for key in params:
        if key not in allowed:
            raise CityError("SYNTAX")


def require_text(params, key):
    """Fetch a required textual field."""
    if key not in params:
        raise CityError("ARG")
    return params[key]


def optional_text(params, key, default=None):
    """Fetch an optional textual field."""
    return params.get(key, default)


def decode_int(params, key, required=True, default=None):
    """Parse a strict base-ten integer, accepting one leading minus sign."""
    if key not in params:
        if required:
            raise CityError("ARG")
        return default
    raw = params[key]
    digits = raw[1:] if raw.startswith("-") else raw
    if not digits or not digits.isdigit() or len(digits) > 16:
        raise CityError("ARG")
    return int(raw, 10)
