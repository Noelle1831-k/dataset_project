"""Line tokenization and strict scalar decoders."""


def tokenize(line):
    """Split a protocol line into whitespace-delimited words."""
    return line.strip().split()


def parse_int(text):
    """Decode an optionally negative base-10 integer, or return None."""
    if not text:
        return None
    body = text[1:] if text[0] == '-' else text
    if not body or not body.isdigit():
        return None
    value = int(body)
    return -value if text[0] == '-' else value


def valid_id(text):
    """Ids are short portable alphanumeric/hyphen/underscore words."""
    if not 1 <= len(text) <= 24:
        return False
    return all(ch.isalnum() or ch in "_-" for ch in text)


def valid_key(text):
    """Protocol keys are lowercase identifiers."""
    return bool(text) and all(ch.islower() or ch == "_" for ch in text)


def parse_pairs(words):
    """Turn `key=value` words into a dict; None means malformed/duplicate."""
    pairs = {}
    for word in words:
        if word.count("=") != 1:
            return None
        key, value = word.split("=", 1)
        if not valid_key(key) or not value or key in pairs:
            return None
        pairs[key] = value
    return pairs


def parse_request(line):
    """Return (uppercase command, pairs), ('', {}) for blank, or None."""
    words = tokenize(line)
    if not words:
        return "", {}
    command = words[0].upper()
    pairs = parse_pairs(words[1:])
    if pairs is None:
        return None
    return command, pairs
