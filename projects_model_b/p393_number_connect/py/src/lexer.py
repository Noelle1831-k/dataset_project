"""Line tokenizer and typed numeric decoders for the number-connect engine."""

LIMITS = {"cap": (1, 4096), "id": (1, 9999), "num": (1, 999), "pos": (-500, 500),
          "undo": (1, 64), "k": (1, 64), "minlen": (1, 64)}


def split_line(raw):
    """Split one raw protocol line into cleaned tokens."""
    text = raw.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    """Decode a strictly signed decimal integer token, or None."""
    if token is None:
        return None
    body = token
    if body[:1] in ("+", "-"):
        body = body[1:]
    if not body or len(body) > 18:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(token)


def in_bounds(value, key):
    """Check a decoded integer against the named inclusive bounds."""
    low, high = LIMITS[key]
    if value is None:
        return False
    return low <= value <= high


def decode_args(tokens, keys):
    """Decode the positional integer arguments named by keys."""
    values = []
    for index, key in enumerate(keys, start=1):
        if index >= len(tokens):
            return None
        number = parse_int(tokens[index])
        if not in_bounds(number, key):
            return None
        values.append(number)
    return values


def arity_ok(tokens, count):
    """Exact token count check including the command word."""
    return len(tokens) == count


def command_of(tokens):
    """Uppercase command word, or empty string for a blank line."""
    if not tokens:
        return ""
    return tokens[0].upper()


def classify(tokens):
    """Return (kind, payload) where kind is one of stop/err/ok."""
    word = command_of(tokens)
    if word in ("EXIT", "QUIT"):
        return ("stop", word)
    if not word:
        return ("err", "SYNTAX")
    return ("ok", word)
