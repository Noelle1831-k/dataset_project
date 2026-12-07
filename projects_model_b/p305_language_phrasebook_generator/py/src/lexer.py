"""Line tokenizer and typed decoders for the phrasebook protocol."""
CATEGORIES = {"greet", "dine", "transit", "shop", "help"}
GOALS = {"travel", "study", "work", "daily"}


def is_word(value, limit=12):
    """Return true for a non-empty bounded ASCII alphanumeric token."""
    if value is None or not 0 < len(value) <= limit:
        return False
    return all(ch.isascii() and ch.isalnum() for ch in value)


def parse_int(value):
    """Decode a bounded signed decimal integer, or None when malformed."""
    if value is None or value == "":
        return None
    digits = value[1:] if value[0] == "-" else value
    if not digits or len(digits) > 9:
        return None
    if any(ch < "0" or ch > "9" for ch in digits):
        return None
    return int(value)


def decode(line):
    """Split a line into a command and unique key=value fields."""
    parts = line.split()
    if not parts:
        return None, None, None
    command = parts[0]
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return command, None, "SYNTAX"
        key, value = token.split("=")
        if not key or not value or key in fields:
            return command, None, "ARG"
        fields[key] = value
    return command, fields, None


def require_fields(fields, allowed, required):
    """Validate exact field names and required members."""
    if fields is None:
        return "ARG"
    if any(key not in allowed for key in fields):
        return "ARG"
    if any(key not in fields for key in required):
        return "ARG"
    return None
