"""Line tokenizer and argument validation helpers for the FunMatch engine."""

INT_LIMIT = 1000000
ID_LIMIT = 16
ID_EXTRA = "_-."


def tokenize(line):
    """Split one input line into raw tokens, dropping empty fragments."""
    if not line:
        return []
    raw = line.replace("\t", " ").replace("\r", " ")
    parts = []
    for piece in raw.split(" "):
        if piece != "":
            parts.append(piece)
    return parts


def split_command(tokens):
    """Return (uppercased command, remaining argument list)."""
    if len(tokens) == 0:
        return ("", [])
    return (tokens[0].upper(), tokens[1:])


def is_ascii_digits(body):
    if len(body) == 0:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def to_int(text):
    """Parse a bounded signed decimal integer; None on any malformed input."""
    if text is None or len(text) == 0 or len(text) > 12:
        return None
    negative = False
    body = text
    if body[0] == "-" or body[0] == "+":
        negative = body[0] == "-"
        body = body[1:]
    if not is_ascii_digits(body):
        return None
    value = int(body)
    if value > INT_LIMIT:
        return None
    return -value if negative else value


def is_id(text):
    """Validate the shared identifier alphabet used by game ids and themes."""
    if text is None or len(text) == 0 or len(text) > ID_LIMIT:
        return False
    for ch in text:
        low = ch.lower()
        if ("a" <= low <= "z") or ("0" <= ch <= "9"):
            continue
        if ch not in ID_EXTRA:
            return False
    return True


def expect_arity(args, low, high):
    """True when the argument count lies inside the inclusive [low, high] band."""
    count = len(args)
    if count < low:
        return False
    return count <= high


def parse_index(text, limit):
    """Parse a 0-based card index, returning -1 when out of range or malformed."""
    value = to_int(text)
    if value is None:
        return -1
    if value < 0 or value >= limit:
        return -1
    return value
