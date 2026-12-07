"""Tokenizer and typed decoders for the NoteArchiver line protocol."""

MAX_WORDS = 1000000
MAX_TAG_LEN = 16
MAX_TAGS = 8
MAX_IDENT = 24
ALPHABET = frozenset("abcdefghijklmnopqrstuvwxyz0123456789_-")


class Request:
    """A parsed command: uppercase verb plus ordered key/value pairs."""

    def __init__(self, verb, pairs, keys):
        self.verb = verb
        self.pairs = pairs
        self.keys = keys


def tokenize(line):
    """Split a raw protocol line on spaces and tabs."""
    cleaned = line.replace("\t", " ").strip()
    return [tok for tok in cleaned.split(" ") if tok]


def decode_ident(text):
    """Validate a short identifier token, returning None when malformed."""
    if text is None or len(text) == 0 or len(text) > MAX_IDENT:
        return None
    for ch in text.lower():
        if ch not in ALPHABET:
            return None
    return text


def decode_int(text, low, high):
    """Decode a bounded decimal integer without any float round-trip."""
    if not text:
        return None
    body = text
    if body[0] in "+-":
        if len(body) == 1:
            return None
        body = body[1:]
    if not body.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def decode_tags(text):
    """Decode a comma separated tag list, deduplicating in place order."""
    if text is None or text == "":
        return None
    raw = text.split(",")
    if len(raw) > MAX_TAGS:
        return None
    tags = []
    for item in raw:
        if len(item) == 0 or len(item) > MAX_TAG_LEN:
            return None
        if decode_ident(item) is None:
            return None
        if item not in tags:
            tags.append(item)
    return tags


def parse_line(line):
    """Parse one line into a Request, or into (None, error code)."""
    tokens = tokenize(line)
    if not tokens:
        return None, "ERR CMD"
    verb = tokens[0].upper()
    if decode_ident(verb) is None:
        return None, "ERR CMD"
    pairs = {}
    keys = []
    for token in tokens[1:]:
        if "=" not in token:
            return None, "ERR ARG"
        key, value = token.split("=", 1)
        key = key.lower()
        if decode_ident(key) is None or key in pairs:
            return None, "ERR KEY"
        pairs[key] = value
        keys.append(key)
    return Request(verb, pairs, keys), None
