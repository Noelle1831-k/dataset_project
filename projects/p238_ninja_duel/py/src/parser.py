STANCES = ("wind", "water", "fire", "shadow")
INT_LIMIT = 1000000000


def tokenize(line):
    parts = []
    cur = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r":
            if cur != "":
                parts.append(cur)
                cur = ""
        else:
            cur += ch
    if cur != "":
        parts.append(cur)
    return parts


def parse_int(tok):
    if tok == "" or len(tok) > 12:
        return None
    i = 0
    neg = False
    if tok[0] == "-":
        neg = True
        i = 1
    if i >= len(tok):
        return None
    val = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        if val > INT_LIMIT:
            return None
        i += 1
    return -val if neg else val


def parse_duel(tok, count):
    if tok == "" or len(tok) > 12:
        return None
    body = tok
    if tok[0] == "d":
        body = tok[1:]
        if body == "" or body[0] == "-":
            return None
    idx = parse_int(body)
    if idx is None or idx < 0 or idx >= count:
        return None
    return idx


def parse_stance(tok):
    for st in STANCES:
        if st == tok:
            return st
    return None


def valid_id(tok):
    if len(tok) < 1 or len(tok) > 16:
        return False
    for ch in tok:
        ok = (ch >= "a" and ch <= "z") or (ch >= "A" and ch <= "Z")
        ok = ok or (ch >= "0" and ch <= "9")
        if not ok:
            return False
    return True


def parse_power(tok):
    val = parse_int(tok)
    if val is None:
        return None
    if val < 1 or val > 20:
        return None
    return val
