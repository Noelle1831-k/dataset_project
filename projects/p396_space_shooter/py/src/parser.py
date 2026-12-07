"""Line tokenizing plus scalar and identifier validation helpers."""

KINDS = ("DRONE", "TURRET", "BOSS")
MODULES = ("WEAPON", "SHIELD", "ENGINE")
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def split_tokens(line):
    return line.split()


def parse_int(tok):
    if tok is None or len(tok) == 0:
        return None
    start = 0
    if tok[0] == "-" or tok[0] == "+":
        start = 1
        if len(tok) == 1:
            return None
    i = start
    while i < len(tok):
        if tok[i] < "0" or tok[i] > "9":
            return None
        i += 1
    return int(tok)


def in_range(value, lo, hi):
    return value is not None and lo <= value <= hi


def valid_id(tok):
    if tok is None or len(tok) < 1 or len(tok) > 16:
        return False
    i = 0
    while i < len(tok):
        if tok[i] not in ID_CHARS:
            return False
        i += 1
    return True


def index_of(table, tok):
    i = 0
    while i < len(table):
        if table[i] == tok:
            return i
        i += 1
    return -1


def kind_index(tok):
    return index_of(KINDS, tok)


def module_index(tok):
    return index_of(MODULES, tok)



def err(code):
    return "ERR " + code
