"""Line tokenizer and scalar decoders for the town protocol."""

VALID_COMMANDS = {
    "INIT", "BUILD", "UPGRADE", "DEMOLISH", "STEP", "REPORT", "UNDO",
    "EXIT", "QUIT",
}


def split_line(raw):
    """Split a raw input line into a command and key/value tokens."""
    text = raw.strip()
    if not text:
        return None, []
    parts = text.split()
    command = parts[0].upper()
    tokens = parts[1:]
    return command, tokens


def decode_pairs(tokens):
    """Decode tokens into a dictionary, rejecting malformed or duplicate keys."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None, "ERR SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            return None, "ERR SYNTAX"
        if not key.isalpha():
            return None, "ERR SYNTAX"
        pairs[key.lower()] = value
    return pairs, None


def decode_int(value):
    """Decode a whole decimal integer without accepting float syntax."""
    if value is None:
        return None
    body = value[1:] if value.startswith("-") else value
    if not body or not body.isdigit():
        return None
    digits = value[0] + body if value.startswith("-") else body
    if len(digits.lstrip("-")) > 12:
        return None
    return int(digits)


def decode_id(value):
    """Validate a compact entity identifier."""
    if value is None or not (1 <= len(value) <= 12):
        return None
    if not all(ch.isalnum() or ch == "_" for ch in value):
        return None
    return value


def decode_type(value):
    """Validate one of the five building archetypes."""
    if value is None:
        return None
    lowered = value.lower()
    if lowered not in {"shop", "tavern", "tower", "park", "shrine"}:
        return None
    return lowered


def require(pairs, name):
    """Return a required argument or a protocol error marker."""
    if name not in pairs:
        return None, "ERR ARG_MISSING key=" + name
    return pairs[name], None


def reject_extra(pairs, allowed):
    """Reject argument names outside a command's declared surface."""
    for key in sorted(pairs):
        if key not in allowed:
            return "ERR UNKNOWN_ARG key=" + key
    return None
