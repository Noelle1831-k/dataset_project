"""Token level validation helpers for the NoteCloud protocol."""

MAX_ID_LEN = 23
MAX_TITLE_LEN = 31
MAX_TAGS = 4


def _is_alnum(ch):
    return ("0" <= ch <= "9") or ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_ident(tok, limit=MAX_ID_LEN):
    if not tok or len(tok) > limit:
        return False
    for ch in tok:
        if not (_is_alnum(ch) or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(tok, lo, hi):
    if not tok:
        return None
    start = 0
    if tok[0] == "+" or tok[0] == "-":
        start = 1
    if start >= len(tok):
        return None
    for i in range(start, len(tok)):
        if tok[i] < "0" or tok[i] > "9":
            return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def parse_tags(tok):
    if tok == "-":
        return []
    parts = tok.split(",")
    if len(parts) > MAX_TAGS:
        return None
    tags = []
    for part in parts:
        if not is_ident(part) or part in tags:
            return None
        tags.append(part)
    return tags


def tag_text(tags):
    if not tags:
        return "-"
    return ",".join(tags)
