"""Token, identifier and integer parsing helpers shared by all commands."""

MODES = ("WALK", "BUS", "TRAIN", "FLY")
PREFS = ("FAST", "CHEAP", "BAL")
MAX_NAME = 12
MAX_DIGITS = 12


def split_line(line):
    """Split a protocol line on runs of blanks; never returns empty tokens."""
    return line.split()


def valid_name(token):
    """Identifiers and nodes are 1..12 ASCII alphanumerics or underscores."""
    if len(token) == 0 or len(token) > MAX_NAME:
        return False
    if not token[0].isalnum():
        return False
    for ch in token:
        if ch.isalnum():
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_int(token):
    """Strict signed decimal parse; None means the token is not an integer."""
    if len(token) == 0 or len(token) > MAX_DIGITS:
        return None
    start = 0
    if token[0] == "-":
        start = 1
        if len(token) == 1:
            return None
    for index in range(start, len(token)):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
    return int(token)


def parse_mode(token):
    """Return the canonical mode name or None when it is unknown."""
    for mode in MODES:
        if token == mode:
            return mode
    return None


def parse_pref(token):
    """Return the canonical preference name or None when it is unknown."""
    for pref in PREFS:
        if token == pref:
            return pref
    return None
