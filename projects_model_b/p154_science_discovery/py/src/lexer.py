"""Line tokenization and scalar validation helpers."""

COMMANDS = ("REGISTER", "RUN", "UPDATE", "REMOVE", "FILTER", "ROLLBACK", "REPORT", "EXIT", "QUIT")
FIELD_NAMES = ("physics", "chemistry", "biology", "astronomy", "geology")
STATUS_NAMES = ("OPEN", "ACTIVE", "VERIFIED", "REMOVED")


def tokenize(line):
    """Split a protocol line on ASCII whitespace."""
    return line.strip().split()


def valid_id(token):
    """Accept an ASCII letter followed by up to 23 word characters."""
    if not token or not ("A" <= token[0] <= "Z" or "a" <= token[0] <= "z"):
        return False
    if len(token) > 24:
        return False
    for ch in token[1:]:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def parse_int(token, low, high):
    """Parse a canonical signed decimal integer within inclusive bounds."""
    if not token:
        return None
    start = 1 if token[0] == "-" else 0
    if start == len(token):
        return None
    for ch in token[start:]:
        if not ("0" <= ch <= "9"):
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_pairs(tokens, allowed):
    """Decode unique key=value tokens; return (ok, mapping)."""
    values = {}
    for token in tokens:
        if token.count("=") != 1:
            return False, {}
        key, value = token.split("=")
        if key not in allowed or key in values or not value:
            return False, {}
        values[key] = value
    return True, values
