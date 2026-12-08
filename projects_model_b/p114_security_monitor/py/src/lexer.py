class LexError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    return line.strip().split()


def parse_pairs(tokens):
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs


def parse_int(raw, label):
    if raw is None or not raw:
        raise LexError("BAD_ARG")
    body = raw[1:] if raw[0] in "+-" else raw
    if not body.isdigit():
        raise LexError("BAD_VALUE")
    value = int(raw)
    if value < -1000000000 or value > 1000000000:
        raise LexError("BAD_VALUE")
    return value


def bounded_int(raw, label, low, high):
    value = parse_int(raw, label)
    if value < low or value > high:
        raise LexError("BAD_VALUE")
    return value


def require_keys(pairs, allowed, required):
    if any(key not in allowed for key in pairs):
        raise LexError("BAD_ARG")
    if any(key not in pairs for key in required):
        raise LexError("BAD_ARG")
