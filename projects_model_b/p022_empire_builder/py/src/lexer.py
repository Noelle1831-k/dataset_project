"""Line tokenizer, key/value guards, and strict integer decoding."""
MAX_PAIRS = 8
MAX_VALUE = 40

class LexError(Exception):
    """Signals a malformed line or numeric field."""

def is_name(text, limit=32):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True

def is_uint(text):
    if not text:
        return False
    start = 0
    if text[0] == "+":
        start = 1
    if start == len(text):
        return False
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return False
    return True

def tokenize(line):
    """Return (command, token dictionary, error code)."""
    text = line.strip()
    if not text:
        return "", {}, None
    fields = text.split()
    command = fields[0].upper()
    if not command or not command.isalpha():
        return command, {}, "SYNTAX"
    tokens = {}
    if len(fields) - 1 > MAX_PAIRS:
        return command, {}, "SYNTAX"
    for field in fields[1:]:
        if field.count("=") != 1:
            return command, {}, "SYNTAX"
        key, value = field.split("=")
        if not is_name(key, 24) or not value or len(value) > MAX_VALUE:
            return command, {}, "SYNTAX"
        if key in tokens:
            return command, {}, "SYNTAX"
        tokens[key] = value
    return command, tokens, None

def decode_uint(tokens, key, minimum=0, maximum=10**9, default=None):
    """Decode a required or defaulted bounded non-negative integer."""
    raw = tokens.get(key, None)
    if raw is None:
        if default is not None:
            return default
        raise LexError(key)
    if not is_uint(raw):
        raise LexError(key)
    value = int(raw)
    if value < minimum or value > maximum:
        raise LexError(key)
    return value

def allowed_keys(tokens, allowed):
    return all(key in allowed for key in tokens)
