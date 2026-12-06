"""Strict tokenizer and field validators shared by every command."""
MAX_ID_DIGITS = 9
PASSWORD_MIN = 1
PASSWORD_MAX = 64
NAME_MAX = 20
SITE_MAX = 40
SEARCH_MAX = 32


def tokenize(line):
    return line.split()


def parse_uint(token, low, high):
    if token is None:
        return None
    if len(token) == 0 or len(token) > MAX_ID_DIGITS:
        return None
    value = 0
    for ch in token:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > high:
            return None
    if value < low:
        return None
    return value


def _alnum(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    return "0" <= ch <= "9"


def valid_vault_name(token):
    if token is None or len(token) == 0 or len(token) > NAME_MAX:
        return False
    for ch in token:
        if not (_alnum(ch) or ch == "_"):
            return False
    return True


def valid_site(token):
    if token is None or len(token) == 0 or len(token) > SITE_MAX:
        return False
    for ch in token:
        if not (_alnum(ch) or ch == "." or ch == "-" or ch == "_"):
            return False
    return True


def valid_search(token):
    if token is None or len(token) == 0 or len(token) > SEARCH_MAX:
        return False
    for ch in token:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def valid_password(token):
    if token is None:
        return False
    n = len(token)
    if n < PASSWORD_MIN or n > PASSWORD_MAX:
        return False
    for ch in token:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def char_class(ch):
    if "a" <= ch <= "z":
        return 0
    if "A" <= ch <= "Z":
        return 1
    if "0" <= ch <= "9":
        return 2
    return 3


def mode_classes(mode):
    """Convert a mode such as "LUD" into an ordered list of class ids."""
    if mode is None or len(mode) == 0 or len(mode) > 4:
        return None
    ids = []
    for ch in mode:
        if ch == "L":
            cid = 0
        elif ch == "U":
            cid = 1
        elif ch == "D":
            cid = 2
        elif ch == "S":
            cid = 3
        else:
            return None
        if cid not in ids:
            ids.append(cid)
    return ids
