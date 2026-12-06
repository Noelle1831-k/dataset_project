"""Small deterministic tokenizer and validators for the SocialBridge CLI."""

VALID_ROLES = ("student", "grad", "pro")


def is_ident(tok):
    if tok is None or len(tok) < 1 or len(tok) > 16:
        return False
    for ch in tok:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def is_field(tok):
    if tok is None or len(tok) < 1 or len(tok) > 12:
        return False
    for ch in tok:
        if ch < "a" or ch > "z":
            return False
    return True


def is_role(tok):
    return tok in VALID_ROLES


def parse_int(tok):
    if tok is None or len(tok) == 0 or len(tok) > 8:
        return None
    start = 1 if tok[0] == "-" else 0
    if start == len(tok):
        return None
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def in_range(tok, low, high):
    num = parse_int(tok)
    if num is None:
        return None
    if num < low or num > high:
        return None
    return num


def normalize_text(words):
    if len(words) == 0:
        return None
    raw = " ".join(words)
    if len(raw) > 60:
        return None
    for ch in raw:
        if ch == " ":
            continue
        code = ord(ch)
        if code < 33 or code > 126 or ch in (chr(34), chr(92)):
            return None
    return raw


def split_line(line):
    return line.strip().split()
