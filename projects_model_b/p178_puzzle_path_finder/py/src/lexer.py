"""Line tokenizer plus typed numeric / identifier decoders for the CLI."""

MAX_TOKENS = 16
INT_LIMIT = 1000000
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    """Split a raw protocol line into at most MAX_TOKENS whitespace tokens."""
    tokens = []
    for raw in line.split():
        if len(tokens) >= MAX_TOKENS:
            break
        tokens.append(raw)
    return tokens


def is_comment(tokens):
    """True when the line is a '#' comment rather than a command."""
    return bool(tokens) and tokens[0].startswith("#")


def split_pairs(tokens):
    """Decode tokens into (COMMAND, [(key, value), ...])."""
    command = tokens[0].upper()
    pairs = []
    for tok in tokens[1:]:
        cut = tok.find("=")
        if cut <= 0 or cut == len(tok) - 1:
            return command, None
        pairs.append((tok[:cut].lower(), tok[cut + 1:]))
    return command, pairs


def decode_int(raw):
    """Decode a bounded signed decimal integer, or None when malformed."""
    if not raw:
        return None
    body = raw[1:] if raw[0] in "+-" else raw
    if not body:
        return None
    for ch in body:
        if ch not in "0123456789":
            return None
    value = int(raw)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def decode_ident(raw):
    """Validate a 1..16 character arrow identifier."""
    if not raw or len(raw) > 16:
        return None
    for ch in raw:
        if ch not in ID_CHARS:
            return None
    return raw


def decode_cell(raw):
    """Decode an 'x,y' coordinate pair into a (x, y) tuple."""
    cut = raw.find(",")
    if cut <= 0 or cut == len(raw) - 1:
        return None
    left = decode_int(raw[:cut])
    right = decode_int(raw[cut + 1:])
    if left is None or right is None:
        return None
    return (left, right)


def lookup(pairs, key):
    """Return the last value bound to key, or None when absent."""
    found = None
    for name, value in pairs:
        if name == key:
            found = value
    return found


def reject_unknown(pairs, allowed):
    """Return True when any pair key falls outside the allowed key set."""
    for name, _ in pairs:
        if name not in allowed:
            return True
    return False
