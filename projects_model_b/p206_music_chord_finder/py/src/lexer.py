"""Line tokenizer and strict scalar decoders for the chord CLI."""
DIGITS = "0123456789"


def split_kv(token):
    """Split one key=value token, returning (key, value) or None."""
    if "=" not in token:
        return None
    key, value = token.split("=", 1)
    if not key or not value:
        return None
    return key, value


def parse_int(text, low, high):
    """Decode a strict decimal integer inside inclusive bounds."""
    if not text:
        return None
    body = text[1:] if text[0] in "-+" else text
    if not body or not all(ch in DIGITS for ch in body):
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def decode_line(raw):
    """Tokenize a command line without interpreting domain fields."""
    text = raw.strip()
    if not text:
        return {"kind": "empty"}
    tokens = text.split()
    head = tokens[0]
    if "=" in head:
        return {"kind": "error", "code": "ERR SYNTAX"}
    args = {}
    for token in tokens[1:]:
        pair = split_kv(token)
        if pair is None or pair[0] in args:
            return {"kind": "error", "code": "ERR SYNTAX"}
        args[pair[0]] = pair[1]
    return {"kind": "command", "command": head.upper(), "args": args}
