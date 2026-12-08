"""Line tokenizer and strict scalar decoders for the squad console."""


def tokenize(line):
    # Splitting on arbitrary whitespace keeps the protocol compact.
    return line.strip().split()


def parse_kv(tokens):
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise ValueError("syntax")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise ValueError("syntax")
        pairs[key] = value
    return pairs


def bounded_int(text, low, high):
    # Reject signs and whitespace forms that differ across language runtimes.
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit():
        raise ValueError("syntax")
    value = int(text)
    if value < low or value > high:
        raise ValueError("range")
    return value


def token_id(text):
    if not (1 <= len(text) <= 16):
        raise ValueError("range")
    for char in text:
        if not (("a" <= char <= "z") or ("A" <= char <= "Z") or ("0" <= char <= "9") or char == "_"):
            raise ValueError("syntax")
    return text


def exact_keys(pairs, required, optional=()):
    # Unknown or missing fields are syntax errors, never silently ignored.
    allowed = set(required) | set(optional)
    if not set(required).issubset(pairs) or not set(pairs).issubset(allowed):
        raise ValueError("syntax")
    return pairs
