"""Line tokenizer and strict scalar decoders for the QuickBite protocol."""

MAX_LINE = 512
MAX_FIELDS = 16
_KEY_CHARS = "abcdefghijklmnopqrstuvwxyz_"
_TOKEN_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_-"
_INT_CHARS = "0123456789"


def decode_int(text, low, high):
    """Decode a canonical signed decimal integer inside inclusive bounds."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "" or any(ch not in _INT_CHARS for ch in body):
        return None
    if len(body) > 15:
        return None
    value = int(body, 10) * sign
    if value < low or value > high:
        return None
    return value


def decode_token(text, low=1, high=20):
    """Normalize a lowercase token and enforce its character/length policy."""
    if text is None or text == "":
        return None
    if len(text) < low or len(text) > high:
        return None
    lowered = text.lower()
    if any(ch not in _TOKEN_CHARS for ch in lowered):
        return None
    if lowered[0] not in "abcdefghijklmnopqrstuvwxyz":
        return None
    return lowered


def decode_key(text):
    """Validate a command argument key before it reaches an operation."""
    if text is None or text == "" or len(text) > 24:
        return None
    lowered = text.lower()
    if lowered[0] not in "abcdefghijklmnopqrstuvwxyz":
        return None
    if any(ch not in _KEY_CHARS for ch in lowered):
        return None
    return lowered


def parse_line(raw):
    """Return (command, pairs) or None when the line is syntactically invalid."""
    line = raw.strip()
    if len(line) > MAX_LINE:
        return None
    fields = line.split()
    if not fields or len(fields) > MAX_FIELDS:
        return None
    command = fields[0].upper()
    if command == "" or any(ch not in "ABCDEFGHIJKLMNOPQRSTUVWXYZ_" for ch in command):
        return None
    pairs = {}
    for field in fields[1:]:
        if field.count("=") != 1:
            return None
        key_text, value_text = field.split("=", 1)
        key = decode_key(key_text)
        if key is None or value_text == "":
            return None
        if key in pairs:
            return None
        pairs[key] = value_text
    return command, pairs


def only_keys(pairs, allowed):
    """Reject unknown or duplicate argument names."""
    return all(key in allowed for key in pairs)


def require_keys(pairs, required):
    """Check that every mandatory key is present."""
    return all(key in pairs for key in required)
