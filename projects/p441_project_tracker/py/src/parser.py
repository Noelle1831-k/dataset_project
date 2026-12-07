"""Token and argument validation helpers for the project tracker CLI."""

STATUSES = ("TODO", "DOING", "DONE")

ID_MAX = 8
PROJECT_MAX = 10
NAME_MAX = 12
INT_MAX = 1000000000


def is_name_token(tok, maxlen):
    if len(tok) < 1 or len(tok) > maxlen:
        return False
    for ch in tok:
        if not (("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def valid_id(tok):
    return is_name_token(tok, ID_MAX)


def valid_project(tok):
    return is_name_token(tok, PROJECT_MAX)


def valid_assignee(tok):
    return is_name_token(tok, NAME_MAX)


def valid_status(tok):
    for s in STATUSES:
        if s == tok:
            return True
    return False


def parse_int(tok):
    if len(tok) == 0:
        return None
    i = 0
    neg = False
    if tok[0] == "-":
        neg = True
        i = 1
    elif tok[0] == "+":
        i = 1
    if i >= len(tok):
        return None
    acc = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        if acc > (INT_MAX - (ord(ch) - 48)) // 10:
            return None
        acc = acc * 10 + (ord(ch) - 48)
        i += 1
    if neg:
        return -acc
    return acc


def parse_range(tok, lo, hi):
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def split_line(line):
    return line.split()


def status_index(tok):
    idx = 0
    for s in STATUSES:
        if s == tok:
            return idx
        idx += 1
    return -1
