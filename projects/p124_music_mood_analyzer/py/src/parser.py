"""Line tokenizer and integer argument validation helpers."""

MAX_ID_LEN = 24
TEMPO_MIN = 30
TEMPO_MAX = 300
FEATURE_MIN = 0
FEATURE_MAX = 100


def tokenize(line):
    """Split a raw stdin line into whitespace-separated tokens."""
    tokens = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t":
            if current != "":
                tokens.append(current)
                current = ""
        else:
            current = current + ch
    if current != "":
        tokens.append(current)
    return tokens


def parse_int(text):
    """Parse an optionally signed decimal integer. Returns None on failure."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    total = 0
    digits = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - ord("0"))
        digits += 1
        if digits > 12:
            return None
    return sign * total


def valid_id(text):
    """An id must be 1..MAX_ID_LEN characters, never a control char."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if ord(ch) < 33 or ord(ch) > 126:
            return False
    if text.upper() in ("QUIT", "EOF"):
        return False
    return True


def check_range(value, low, high):
    """Return True when low <= value <= high."""
    if value is None:
        return False
    return low <= value <= high


def validate_track_args(tokens):
    """Validate tokens[1:] for ADD/SET. Returns (id, feats) or an error code."""
    if len(tokens) != 6:
        return None, "ARG_COUNT"
    track_id = tokens[1]
    if not valid_id(track_id):
        return None, "BAD_ID"
    values = []
    for index in range(2, 6):
        parsed = parse_int(tokens[index])
        if parsed is None:
            return None, "BAD_INT"
        values.append(parsed)
    if not check_range(values[0], TEMPO_MIN, TEMPO_MAX):
        return None, "RANGE"
    for index in range(1, 4):
        if not check_range(values[index], FEATURE_MIN, FEATURE_MAX):
            return None, "RANGE"
    return (track_id, values), None


def parse_command(tokens):
    """Normalize the leading command token. Returns (cmd, rest) or (None, None)."""
    if tokens is None or len(tokens) == 0:
        return None, None
    cmd = tokens[0].upper()
    return cmd, tokens[1:]
