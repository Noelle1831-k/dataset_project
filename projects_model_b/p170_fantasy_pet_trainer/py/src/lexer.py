"""Line tokenization and strict integer decoding for the trainer CLI."""

MAX_TOKENS = 16
MAX_TOKEN_LEN = 64


def tokenize(line):
    """Return (command, args) or None when token limits are exceeded."""
    parts = line.strip().split()
    if not parts or len(parts) > MAX_TOKENS:
        return None
    if any(len(part) > MAX_TOKEN_LEN for part in parts):
        return None
    return parts[0].upper(), parts[1:]


def parse_int(raw, low=None, high=None):
    """Decode a base-10 integer, enforcing optional inclusive bounds."""
    if raw is None or raw == "":
        return False, 0
    body = raw[1:] if raw[0] in "+-" else raw
    if not body or not body.isdigit():
        return False, 0
    value = int(raw)
    if low is not None and value < low:
        return False, 0
    if high is not None and value > high:
        return False, 0
    return True, value


def valid_id(raw):
    """Accept compact lowercase identifiers used as pet keys."""
    if not raw or len(raw) > 16:
        return False
    allowed = "abcdefghijklmnopqrstuvwxyz0123456789_"
    return all(ch in allowed for ch in raw)


def species_code(raw):
    """Map canonical species names to stable integer codes."""
    table = {"dragon": 0, "unicorn": 1, "phoenix": 2}
    return table.get(raw.lower(), -1)


def skill_code(raw):
    """Map trainable skill names to stable integer codes."""
    table = {"power": 0, "speed": 1, "bond": 2}
    return table.get(raw.lower(), -1)
