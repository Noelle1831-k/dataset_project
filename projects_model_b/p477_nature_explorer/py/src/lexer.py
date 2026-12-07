"""Line tokenizer and typed argument decoding for the field-log protocol."""

MAX_ID_LEN = 16
ALNUM = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789")
ID_EXTRA = {"_", "-"}
DIGITS = set("0123456789")


def split_line(line):
    """Whitespace split of one raw protocol line."""
    return line.strip().split()


def is_id(text):
    """True for 1..16 ASCII alphanumerics plus underscore and dash."""
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not (ch in ALNUM or ch in ID_EXTRA):
            return False
    return True


def parse_tokens(tokens):
    """Decode KEY=VALUE tokens into a dict, or None on malformed input."""
    result = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, _, value = token.partition("=")
        if not key or not value or key in result:
            return None
        result[key] = value
    return result


def to_int(text, low, high):
    """Decode a bounded base-10 integer; returns (ok, value)."""
    if not text or len(text) > 12:
        return False, 0
    body = text[1:] if text[0] == "-" else text
    if not body:
        return False, 0
    for ch in body:
        if ch not in DIGITS:
            return False, 0
    value = int(text)
    if value < low or value > high:
        return False, 0
    return True, value


def pick_enum(text, allowed):
    """Return text when it belongs to the closed vocabulary, else None."""
    if text in allowed:
        return text
    return None


def has_exact_keys(kv, required):
    """Every required key present and no unexpected extras."""
    for key in required:
        if key not in kv:
            return False
    for key in kv:
        if key not in required:
            return False
    return True
