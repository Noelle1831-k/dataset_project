"""Line tokenizer plus strict integer and key=value decoders."""

MAX_UINT_DIGITS = 9


def split_words(line):
    """Split a raw protocol line into whitespace-separated words."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_pairs(words):
    """Decode key=value words into a dict; None signals malformed syntax."""
    pairs = {}
    for word in words:
        if "=" not in word:
            return None
        key, value = word.split("=", 1)
        if key == "" or value == "":
            return None
        if key in pairs:
            return None
        pairs[key] = value
    return pairs


def unknown_keys(pairs, allowed):
    """Return keys outside the allowed set, in deterministic order."""
    extra = []
    for key in pairs:
        if key not in allowed:
            extra.append(key)
    return extra


def parse_uint(text):
    """Parse a non-negative decimal integer, or return None."""
    if not text or len(text) > MAX_UINT_DIGITS:
        return None
    total = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
    return total


def decode_uint(pairs, key, low, high):
    """Fetch and range-check a required unsigned field."""
    if key not in pairs:
        return None
    value = parse_uint(pairs[key])
    if value is None or value < low or value > high:
        return None
    return value


def decode_optional_uint(pairs, key, low, high):
    """Fetch and range-check an optional unsigned field."""
    if key not in pairs:
        return None
    value = parse_uint(pairs[key])
    if value is None or value < low or value > high:
        return None
    return value
