"""Line tokenizer and primitive argument parsers for TeamManager."""

ROLES = ("gk", "def", "mid", "fwd")


def tokenize(line):
    """Split a command line on spaces and tabs, dropping empty fields."""
    parts = []
    cur = []
    for ch in line.strip():
        if ch == " " or ch == "\t":
            if cur:
                parts.append("".join(cur))
                cur = []
        else:
            cur.append(ch)
    if cur:
        parts.append("".join(cur))
    return parts


def parse_int(text, low, high):
    """Parse a decimal integer inside [low, high]; None when malformed."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-" or body[0] == "+":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    if len(body) > 12:
        return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_role(text):
    for role in ROLES:
        if text == role:
            return role
    return None


def valid_id(text, max_len=16):
    """Identifier: ASCII letters, digits, underscore or dash, 1..16 chars."""
    if text is None or text == "" or len(text) > max_len:
        return False
    for ch in text:
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def exactly(tokens, count):
    return len(tokens) == count
