"""Line tokenizer and strict integer validation helpers."""

MAX_INT = 99999999


def tokenize(line):
    """Split a raw line into trimmed tokens, collapsing repeated spaces."""
    if line is None:
        return []
    raw = line.strip()
    if raw == "":
        return []
    tokens = []
    for piece in raw.split():
        clean = piece.strip()
        if len(clean) > 0:
            tokens.append(clean)
    return tokens


def is_ident(text):
    """Identifiers are 1..32 chars of letters, digits, underscore or dash."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > 32:
        return False
    for ch in text:
        if ch.isdigit() or ch.isalpha():
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(text):
    """Parse a signed base-10 integer; return None when malformed."""
    if text is None or len(text) == 0:
        return None
    sign = 1
    idx = 0
    if text[0] == "-":
        sign = -1
        idx = 1
    elif text[0] == "+":
        idx = 1
    if idx >= len(text):
        return None
    digits = 0
    value = 0
    while idx < len(text):
        ch = text[idx]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_INT:
            return None
        digits += 1
        idx += 1
    if digits == 0:
        return None
    return sign * value


def parse_range(text, low, high):
    """Parse an integer and enforce an inclusive [low, high] window."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_flag(text):
    """Optional boolean-ish token used by filter shortcuts."""
    if text is None:
        return None
    low = text.lower()
    if low == "1" or low == "true" or low == "yes":
        return 1
    if low == "0" or low == "false" or low == "no":
        return 0
    return None
