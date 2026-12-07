"""Line tokenizer and strict scalar decoders for StaffEfficiency."""

COMMANDS = {"HIRE", "ASSIGN", "FEEDBACK", "TRAIN", "ROLLBACK", "FILTER", "REPORT"}
EXITS = {"EXIT", "QUIT"}
MAX_TOKENS = 12


def split_line(line):
    """Split a protocol line into whitespace-delimited tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def command_of(tokens):
    """Return the upper-case command word, or None for an empty line."""
    if not tokens:
        return None
    return tokens[0].upper()


def parse_int(token, low, high):
    """Decode one bounded decimal integer without accepting extra syntax."""
    if token is None or not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body.isdigit() or len(body) > 9:
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    """Identifiers are lowercase letters, digits and underscores, length 1..16."""
    if token is None or len(token) < 1 or len(token) > 16:
        return False
    for char in token:
        if not (char.isascii() and (char.islower() or char.isdigit() or char == "_")):
            return False
    return token[0].isalpha()


def parse_kv(tokens, allowed):
    """Parse exact key=value tokens, rejecting duplicates and stray tokens."""
    result = {}
    for token in tokens:
        if token.count("=") != 1:
            return None
        key, value = token.split("=", 1)
        if key not in allowed or key in result or not value:
            return None
        result[key] = value
    return result
