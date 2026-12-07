"""Line tokenizer plus typed decoders shared by every command handler."""

SPORTS = ("SOCCER", "HOOPS", "TENNIS", "RELAY")
ID_PREFIX = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
ID_CHARS = ID_PREFIX + "0123456789_-"
DIGITS = "0123456789"


def split_tokens(line):
    """Split one protocol line into whitespace-free tokens."""
    return [tok for tok in line.strip().split() if tok]


def split_command(tokens):
    """Return (command, key/value dict) or (command, None) when malformed."""
    if not tokens:
        return None, None
    command = tokens[0].upper()
    pairs = {}
    for token in tokens[1:]:
        if "=" not in token:
            return command, None
        key, _, raw = token.partition("=")
        key = key.lower()
        if not key or key in pairs:
            return command, None
        pairs[key] = raw
    return command, pairs


def decode_id(raw, limit=16):
    """Decode an entity identifier, returning None when invalid."""
    if raw is None or len(raw) < 1 or len(raw) > limit:
        return None
    if raw[0] not in ID_PREFIX:
        return None
    for ch in raw:
        if ch not in ID_CHARS:
            return None
    return raw


def decode_int(raw, low, high):
    """Decode a plain non-negative decimal integer inside [low, high]."""
    if raw is None or raw == "" or len(raw) > 9:
        return None
    for ch in raw:
        if ch not in DIGITS:
            return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def decode_enum(raw, allowed):
    """Decode one enumeration token, case-insensitively."""
    if raw is None:
        return None
    upper = raw.upper()
    return upper if upper in allowed else None


def keys_ok(pairs, allowed, required):
    """Check that every required key exists and nothing else is present."""
    if pairs is None:
        return False
    for key in required:
        if key not in pairs:
            return False
    for key in pairs:
        if key not in allowed:
            return False
    return True
