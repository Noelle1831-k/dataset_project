"""Token decoding and range validation for the trip planner protocol."""
import string

_ID_CHARS = set(string.ascii_letters + string.digits + "_-")


def split_line(line):
    """Return whitespace-delimited protocol tokens."""
    return line.strip().split()


def is_identifier(token):
    """Check the shared token shape used for ids and place names."""
    return 1 <= len(token) <= 32 and all(ch in _ID_CHARS for ch in token)


def parse_int(text, low, high):
    """Parse a bounded decimal integer or return None."""
    if not text or (text[0] in "+-" and len(text) == 1):
        return None
    if text[0] == "+":
        text = text[1:]
    if not text or not text.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_fields(tokens, bounds):
    """Decode unique key=value assignments against a range map."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, raw = token.split("=", 1)
        if key not in bounds or key in fields:
            return None
        value = parse_int(raw, bounds[key][0], bounds[key][1])
        if value is None:
            return None
        fields[key] = value
    return fields
