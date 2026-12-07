"""Line tokenizer and typed field decoders for the collaboration protocol."""

IDENT_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class LexError(Exception):
    """Raised when a protocol line cannot be decoded."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line on arbitrary blanks, dropping empty tokens."""
    return [part for part in line.strip().split() if part]


def parse_command(tokens):
    """Return the uppercased command word of a token list."""
    if not tokens:
        raise LexError("SYNTAX")
    return tokens[0].upper()


def parse_pairs(tokens, allowed):
    """Decode `key=value` tokens into a dict, rejecting unknown keys."""
    pairs = {}
    for raw in tokens:
        if "=" not in raw:
            raise LexError("SYNTAX")
        key, value = raw.split("=", 1)
        key = key.strip().lower()
        if key == "" or value == "":
            raise LexError("SYNTAX")
        if key not in allowed:
            raise LexError("ARG")
        if key in pairs:
            raise LexError("ARG")
        pairs[key] = value
    return pairs


def parse_int(raw, minimum, maximum):
    """Strict signed integer decode with explicit inclusive bounds."""
    text = raw.strip()
    body = text[1:] if text[:1] == "-" else text
    if body == "" or not body.isdigit():
        raise LexError("ARG")
    if len(body) > 1 and body[0] == "0":
        raise LexError("ARG")
    value = int(text)
    if value < minimum or value > maximum:
        raise LexError("RANGE")
    return value


def parse_ident(raw, max_len=16):
    """Validate and return an identifier token."""
    if len(raw) > max_len:
        raise LexError("ARG")
    for ch in raw:
        if ch not in IDENT_CHARS:
            raise LexError("ARG")
    return raw


def require_keys(pairs, required):
    """Ensure every required key is present, else a syntax/arg error."""
    for key in required:
        if key not in pairs:
            raise LexError("SYNTAX")
    return pairs
