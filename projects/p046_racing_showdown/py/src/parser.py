"""Line tokenizer and primitive validators for the racing showdown engine."""

VALID_CLASSES = ("stock", "rally", "formula")
VALID_FEATS = ("nitro", "drift", "slipstream")


def tokenize(line):
    """Split a raw protocol line on runs of ASCII whitespace."""
    parts = []
    buf = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if buf:
                parts.append("".join(buf))
                buf = []
        else:
            buf.append(ch)
    if buf:
        parts.append("".join(buf))
    return parts


def parse_int(text):
    """Strict signed integer parse; returns None when the token is not numeric."""
    if not text:
        return None
    start = 0
    if text[0] == "-" or text[0] == "+":
        start = 1
    if start >= len(text):
        return None
    digits = text[start:]
    for ch in digits:
        if ch < "0" or ch > "9":
            return None
    value = int(digits)
    if text[0] == "-":
        value = -value
    return value


def parse_command(line):
    """Return (verb, args) with the verb upper-cased, or (None, []) if absent."""
    tokens = tokenize(line)
    if not tokens:
        return (None, [])
    verb = tokens[0].upper()
    return (verb, tokens[1:])


def valid_id(text):
    if len(text) < 1 or len(text) > 12:
        return False
    alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
    for ch in text:
        if ch not in alphabet:
            return False
    return True


def valid_class(text):
    return text in VALID_CLASSES


def valid_feat(text):
    return text in VALID_FEATS


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high


def require_count(args, expected):
    """Uniform arity gate shared by every command handler."""
    return len(args) == expected
