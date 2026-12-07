"""Line tokenizer and strict scalar parsers for the Gravity Speedway protocol."""

MAX_INT = 2000000000
ID_MAX = 16


def tokenize(line):
    tokens = []
    cur = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if cur:
                tokens.append("".join(cur))
                cur = []
        else:
            cur.append(ch)
    if cur:
        tokens.append("".join(cur))
    return tokens


def parse_int(tok):
    if not tok:
        return None
    i = 0
    neg = False
    head = tok[0]
    if head == "+" or head == "-":
        neg = head == "-"
        i = 1
    if i >= len(tok):
        return None
    val = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        if val > MAX_INT:
            return None
        i += 1
    if neg:
        return -val
    return val


def parse_id(tok):
    if not tok or len(tok) > ID_MAX:
        return None
    i = 0
    while i < len(tok):
        ch = tok[i]
        good = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")
        if not good and ch != "_" and ch != "-":
            return None
        i += 1
    return tok


def parse_range(tok, lo, hi):
    val = parse_int(tok)
    if val is None:
        return None
    if val < lo or val > hi:
        return None
    return val


def arity_ok(args, want):
    return len(args) == want


def emit(text):
    print(text)
