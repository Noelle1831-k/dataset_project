"""Line tokenizer and typed field decoders for the Speed Shift CLI."""

ID_MAX = 12
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    if line is None:
        return []
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_valid_id(text):
    """A car or race identifier is short and alphanumeric plus '_' / '-'."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > ID_MAX:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def decode_int(text):
    """Decode a base-10 integer, returning None for anything malformed."""
    if text is None or text == "":
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None
    try:
        return int(text, 10)
    except ValueError:
        return None


def decode_bounded(text, lo, hi):
    """Decode an integer and enforce an inclusive range in one step."""
    value = decode_int(text)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def split_csv(text):
    """Split a comma separated list, rejecting empty members."""
    if text is None or text == "":
        return None
    parts = text.split(",")
    if len(parts) == 0:
        return None
    for part in parts:
        if part == "":
            return None
    return parts


def expect_arity(tokens, count):
    """True when the token list has exactly count entries."""
    return len(tokens) == count
