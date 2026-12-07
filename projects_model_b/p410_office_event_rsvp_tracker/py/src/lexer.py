"""Tokenizer and typed decoders for the RSVP line protocol."""

STATUS_VALUES = ("no", "wait", "yes")
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def split_line(line):
    """Split one protocol line on ASCII whitespace."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode key=value tokens into a dictionary; None means syntax error."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            return None
        pairs[key] = value
    return pairs


def parse_int(text, lower, upper):
    """Parse a strict base-10 integer and enforce inclusive bounds."""
    if text is None or text == "" or text == "-":
        return None
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        return None
    for char in text[start:]:
        if char < "0" or char > "9":
            return None
    value = int(text)
    if value < lower or value > upper:
        return None
    return value


def valid_id(text):
    """Check the portable identifier alphabet and length."""
    if not text or len(text) > 16:
        return False
    return all(char in ID_CHARS for char in text)


def valid_status(text):
    """Return True only for the three supported RSVP states."""
    return text in STATUS_VALUES


def require_keys(pairs, allowed):
    """Reject missing, extra, or duplicate keys."""
    if pairs is None or len(pairs) != len(allowed):
        return False
    return all(key in pairs for key in allowed)
