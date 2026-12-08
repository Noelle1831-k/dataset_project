"""Line tokenizer and strict request decoder."""


def tokenize(line):
    """Split a raw protocol line into non-empty tokens."""
    return [part for part in line.strip().split() if part]


def decode_int(text, low, high):
    """Decode one bounded base-10 integer; return None on syntax or range failure."""
    if text is None or text == "":
        return None
    if text[0] == "-":
        return None
    if any(ch < "0" or ch > "9" for ch in text):
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_pairs(parts):
    """Decode key=value tokens into a dict, rejecting duplicates and bare tokens."""
    pairs = {}
    for token in parts:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key in pairs:
            return None
        pairs[key] = value
    return pairs


def decode_request(line):
    """Return (command, pairs) or None for blank/comment lines."""
    parts = tokenize(line)
    if not parts:
        return None
    command = parts[0].upper()
    if len(parts) == 1:
        return command, {}
    pairs = parse_pairs(parts[1:])
    if pairs is None:
        return command, None
    return command, pairs


def validate_keys(pairs, required, optional=()):
    """Check required and allowed key sets without reflection."""
    if pairs is None:
        return False
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in pairs):
        return False
    return all(key in pairs for key in required)
