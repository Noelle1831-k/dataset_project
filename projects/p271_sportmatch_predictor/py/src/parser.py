MAX_ID_LEN = 16
MAX_STAT = 1000000


def tokenize(line):
    parts = []
    cur = []
    for ch in line.strip():
        if ch == " " or ch == "\t" or ch == "\r":
            if cur:
                parts.append("".join(cur))
                cur = []
            continue
        cur.append(ch)
    if cur:
        parts.append("".join(cur))
    return parts


def is_id(tok):
    if tok is None or len(tok) == 0 or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        low = "a" <= ch <= "z"
        up = "A" <= ch <= "Z"
        dig = "0" <= ch <= "9"
        if not (low or up or dig or ch == "_"):
            return False
    return True


def parse_int(tok):
    if tok is None or len(tok) == 0 or len(tok) > 9:
        return None
    idx = 0
    neg = False
    if tok[0] == "-":
        neg = True
        idx = 1
    elif tok[0] == "+":
        idx = 1
    if idx >= len(tok):
        return None
    val = 0
    while idx < len(tok):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        idx += 1
    return -val if neg else val


def parse_nonneg(tok):
    val = parse_int(tok)
    if val is None or val < 0 or val > MAX_STAT:
        return None
    return val


def arg_count(tokens, want):
    return len(tokens) - 1 == want


def parse_status(tok):
    if tok is None:
        return None
    if tok == "ALL":
        return "ALL"
    if tok == "PENDING":
        return "PENDING"
    if tok == "EVALUATED":
        return "EVALUATED"
    return None
