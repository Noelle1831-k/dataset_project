"""Line tokenizer and typed decoders for the SafeScan protocol."""

MAX_TOKEN = 64
VERBS = (
    "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
    "FILTER", "LEADERBOARD", "REPORT", "INSPECT", "EXIT", "QUIT",
)


def split_line(line):
    """Return (verb, args) or (None, []) when the line is malformed."""
    text = line.strip()
    if text == "":
        return None, []
    if len(text) > 512:
        return None, []
    parts = text.split()
    if len(parts) > 8:
        return None, []
    verb = parts[0].upper()
    if verb not in VERBS:
        return verb, parts[1:]
    return verb, parts[1:]


def parse_int(token):
    """Decode a signed decimal token; None when it is not pure digits."""
    if token is None or token == "" or len(token) > 12:
        return None
    digit_start = 0
    if token[0] in "+-":
        digit_start = 1
        if len(token) == 1:
            return None
    digits = token[digit_start:]
    if not digits.isdigit():
        return None
    if len(digits) > 1 and digits[0] == "0":
        return None
    value = int(token)
    return value


def parse_uint(token, low, high):
    """Decode an unsigned bounded integer; None when out of range."""
    if token is None or token == "":
        return None
    if token[0] == "-":
        return None
    if token[0] == "+":
        token = token[1:]
        if token == "":
            return None
    if not token.isdigit():
        return None
    if len(token) > 1 and token[0] == "0":
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_id(token):
    """Decode a record identifier (1..16 alphanumeric characters)."""
    if token is None or token == "" or len(token) > 16:
        return None
    for ch in token:
        if not (ch.isalnum() and ord(ch) < 128):
            return None
    return token


def parse_path(token):
    """Decode a path token (1..48 printable non-space characters)."""
    if token is None or token == "" or len(token) > 48:
        return None
    for ch in token:
        if ord(ch) < 33 or ord(ch) > 126:
            return None
    return token


def parse_mode(token, allowed):
    """Lowercase a filter/update mode and check membership."""
    if token is None:
        return None
    mode = token.lower()
    if mode in allowed:
        return mode
    return None
