def tokenize(line):
    return line.strip().split()


def is_ident(tok):
    if not tok:
        return False
    if len(tok) > 32:
        return False
    i = 0
    while i < len(tok):
        ch = tok[i]
        is_digit = "0" <= ch <= "9"
        is_upper = "A" <= ch <= "Z"
        is_lower = "a" <= ch <= "z"
        if not (is_digit or is_upper or is_lower or ch == "_" or ch == "-"):
            return False
        i += 1
    return True


def parse_int(tok, lo, hi):
    if not tok:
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
    if len(tok) - i > 9:
        return None
    val = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        i += 1
    if neg:
        val = -val
    if val < lo or val > hi:
        return None
    return val


def valid_kind(tok):
    return tok == "MOD" or tok == "CLASS"


def valid_filter(tok):
    return tok == "MOD" or tok == "CLASS" or tok == "ALL"
