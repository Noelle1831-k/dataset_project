"""Token decoding, numeric parsing and defensive validation for the CLI."""

MAX_ID_LEN = 16
MAX_NAME_LEN = 24
MAX_SEED = 1000000000
MAX_UNDO = 50
MAX_LIMIT = 10


def split_line(line):
    """Split a raw protocol line on arbitrary whitespace."""
    return line.strip().split()


def is_name(text):
    """Names are short alphanumeric/underscore tokens."""
    if not text or len(text) > MAX_NAME_LEN:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def parse_int(text, low, high):
    """Strict decimal integer decoder with inclusive bounds."""
    if text is None or text == "":
        return None
    start = 1 if text[0] in "+-" else 0
    if start == 1 and len(text) == 1:
        return None
    for i in range(start, len(text)):
        if not ("0" <= text[i] <= "9"):
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    """Entity identifiers share the name character set, shorter bound."""
    if text is None or not text or len(text) > MAX_ID_LEN:
        return None
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return None
    return text


def parse_tokens(line):
    """Return (command, params) or (None, None); params keep last value."""
    parts = split_line(line)
    if not parts:
        return None, None
    command = parts[0].upper()
    params = {}
    for item in parts[1:]:
        if "=" not in item:
            return None, None
        key, value = item.split("=", 1)
        key = key.lower()
        if not key or not value:
            return None, None
        params[key] = value
    return command, params


def require(params, *keys):
    """True when every key is present exactly once (last-wins map)."""
    for key in keys:
        if key not in params:
            return False
    return True


def exclusive(params, allowed):
    """Reject unknown key=value options for a command."""
    for key in params:
        if key not in allowed:
            return False
    return True
