"""Line tokenizer and typed decoders for the MenuExpress protocol."""

MAX_TOKENS = 9
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    """Split a line into a command and a key/value dictionary."""
    text = line.strip()
    if not text:
        return None, {}, None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        return None, {}, "SYNTAX"
    command = parts[0].upper()
    pairs = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return None, {}, "SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in pairs:
            return None, {}, "SYNTAX"
        pairs[key] = value
    return command, pairs, None


def check_schema(pairs, required, optional=()):
    """Validate exact key membership; return an error code or None."""
    allowed = set(required) | set(optional)
    for key in sorted(pairs):
        if key not in allowed:
            return "ARG"
    for key in required:
        if key not in pairs:
            return "ARG"
    return None


def parse_int(text, low, high):
    """Decode a non-negative base-10 integer within inclusive bounds."""
    if not text or len(text) > 9:
        return None, "ARG"
    for ch in text:
        if ch < "0" or ch > "9":
            return None, "ARG"
    value = int(text)
    if value < low or value > high:
        return None, "ARG"
    return value, None


def parse_id(text):
    """Decode a short protocol identifier."""
    if not text or len(text) > 16:
        return None, "ARG"
    for ch in text:
        if ch not in ID_CHARS:
            return None, "ARG"
    return text, None


def parse_name(text):
    """Decode a compact display word."""
    if not text or len(text) > 24:
        return None, "ARG"
    for ch in text:
        if ch not in ID_CHARS:
            return None, "ARG"
    return text, None


def parse_enum(text, allowed):
    """Decode one of a fixed set of literal values."""
    if text not in allowed:
        return None, "ARG"
    return text, None


def parse_csv(text, limit):
    """Decode a bounded comma-separated identifier list."""
    pieces = text.split(",")
    if not pieces or len(pieces) > limit:
        return None, "ARG"
    values = []
    for piece in pieces:
        value, err = parse_id(piece)
        if err:
            return None, err
        if value in values:
            return None, "ARG"
        values.append(value)
    return values, None
