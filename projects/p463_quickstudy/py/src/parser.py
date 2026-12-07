"""Token, field and integer parsing helpers for QuickStudy."""

INT_LIMIT = 1000000000


def trim(text):
    return text.strip()


def split_fields(text):
    """Split a pipe-delimited payload and trim every field."""
    if text is None:
        return []
    parts = text.split("|")
    fields = []
    for part in parts:
        fields.append(part.strip())
    return fields


def parse_int(text):
    """Parse a strict signed decimal integer, returning None on failure."""
    if text is None:
        return None
    token = text.strip()
    if token == "":
        return None
    sign = 1
    index = 0
    if token[0] == "+" or token[0] == "-":
        if token[0] == "-":
            sign = -1
        index = 1
    if index >= len(token):
        return None
    digits = 0
    value = 0
    while index < len(token):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        digits += 1
        index += 1
    if digits == 0:
        return None
    return sign * value


def valid_token(text, limit):
    if text is None:
        return False
    if len(text) < 1 or len(text) > limit:
        return False
    for ch in text:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        ok = ok or ("0" <= ch <= "9") or ch == "_" or ch == "-"
        if not ok:
            return False
    return True


def valid_id(text):
    return valid_token(text, 32)


def valid_category(text):
    return valid_token(text, 30)


def normalize_category(text):
    return text.lower()


def parse_range(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def command_split(line):
    """Return an upper-case command and its trimmed payload."""
    text = trim(line)
    if text == "":
        return "", ""
    split_at = -1
    for index, ch in enumerate(text):
        if ch == " " or ch == "\t":
            split_at = index
            break
    if split_at < 0:
        return text.upper(), ""
    return text[:split_at].upper(), trim(text[split_at + 1:])
