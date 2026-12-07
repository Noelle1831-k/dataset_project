"""Line tokenizer and argument validation helpers."""

NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")
MAX_NAME_LEN = 32
MAX_DIR_LEN = 24
MAX_SIZE = 1000000000
MAX_TOP = 100000
MAX_UNDO = 10000


def tokenize(line):
    cleaned = line.strip()
    if not cleaned:
        return []
    return cleaned.split()


def valid_label(text, limit):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if ch not in NAME_CHARS:
            return False
    return True


def parse_uint(token):
    """Return the non-negative integer or None when malformed."""
    if not token or len(token) > 12:
        return None
    if not token.isdigit():
        return None
    value = int(token)
    if value > MAX_SIZE:
        return None
    return value


def parse_count(token, limit):
    value = parse_uint(token)
    if value is None or value < 1 or value > limit:
        return None
    return value


def parse_name(token):
    if not valid_label(token, MAX_NAME_LEN):
        return None
    return token


def parse_dir(token):
    if not valid_label(token, MAX_DIR_LEN):
        return None
    return token


def classify(line):
    """Split a raw line into (verb, args) with the verb untouched."""
    parts = tokenize(line)
    if not parts:
        return "", []
    return parts[0], parts[1:]
