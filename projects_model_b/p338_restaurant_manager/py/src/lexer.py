"""Line lexer and strict scalar decoding."""
MAX_TOKENS = 12


class LexError(Exception):
    """Carries a stable ERR code for malformed syntax or scalars."""
    def __init__(self, code):
        self.code = code


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    toks = text.split()
    if len(toks) > MAX_TOKENS:
        raise LexError("SYNTAX")
    for tok in toks:
        if len(tok) > 63:
            raise LexError("SYNTAX")
    return toks


def parse_pairs(toks):
    pairs = {}
    for tok in toks:
        if tok.count("=") != 1:
            raise LexError("SYNTAX")
        key, val = tok.split("=")
        if not key or not val or key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = val
    return pairs


def parse_int(value):
    if value == "":
        raise LexError("BAD_ARG")
    body = value[1:] if value[0] in "+-" else value
    if not body or not body.isdigit():
        raise LexError("BAD_ARG")
    num = int(value)
    if num < -(1 << 62) or num > (1 << 62):
        raise LexError("RANGE")
    return num


def only_keys(pairs, allowed):
    if set(pairs) != set(allowed):
        raise LexError("SYNTAX")


def need(pairs, key):
    if key not in pairs:
        raise LexError("SYNTAX")
    return pairs[key]


def bounded(pairs, key, lo, hi):
    num = parse_int(need(pairs, key))
    if num < lo or num > hi:
        raise LexError("RANGE")
    return num
