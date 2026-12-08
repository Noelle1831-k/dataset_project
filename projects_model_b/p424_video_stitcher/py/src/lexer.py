"""Strict line tokenization and scalar decoders for the CLI protocol."""
class Args:
    """Immutable-ish key/value argument map."""
    def __init__(self, pairs):
        self.data = {}
        for key, value in pairs:
            self.data[key] = value
    def has(self, key):
        return key in self.data
    def get(self, key, fallback=None):
        return self.data.get(key, fallback)
    def only(self, allowed):
        return all(key in allowed for key in self.data)

def tokenize(line):
    """Split on ASCII whitespace."""
    return line.strip().split()

def parse_args(tokens):
    """Decode key=value tokens; reject malformed or duplicate keys."""
    pairs = []
    seen = set()
    for token in tokens:
        if token.count("=") != 1:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in seen:
            return None
        if not key.isascii() or not key.islower() or not key.replace("_", "").isalpha():
            return None
        seen.add(key)
        pairs.append((key, value))
    return Args(pairs)

def is_int(text):
    if not text or text in ("+", "-"):
        return False
    body = text[1:] if text[0] in "+-" else text
    return body.isascii() and body.isdigit()

def to_int(text):
    return int(text, 10) if is_int(text) else None

def bounded(text, low, high):
    value = to_int(text)
    if value is None or value < low or value > high:
        return None
    return value

def is_identifier(text, limit=16):
    if not text or len(text) > limit or not text.isascii():
        return False
    return text[0].isalpha() and all(ch.isalnum() for ch in text)

def csv_ids(text, limit=16):
    parts = text.split(",")
    if not 1 <= len(parts) <= 8:
        return None
    if len(set(parts)) != len(parts):
        return None
    if any(not is_identifier(part, limit) for part in parts):
        return None
    return parts
