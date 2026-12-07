"""Line tokenizer, integer/kind/name validators for the case engine."""

KINDS = ["UNIT", "EDGE", "ERR", "PERF"]
MIN_ARG = -1000
MAX_ARG = 1000
MAX_NAME = 16


def tokenize(line):
    return line.split()


def parse_int(tok):
    if not tok:
        return None
    i = 0
    neg = False
    if tok[0] == "-":
        neg = True
        i = 1
    if i >= len(tok):
        return None
    j = i
    while j < len(tok) and "0" <= tok[j] <= "9":
        j += 1
    if j != len(tok):
        return None
    val = int(tok[i:j])
    if neg:
        val = -val
    return val


def parse_kind(tok):
    for i in range(len(KINDS)):
        if KINDS[i] == tok:
            return i
    return -1


def kind_name(idx):
    if idx < 0 or idx >= len(KINDS):
        return "?"
    return KINDS[idx]


def valid_name(tok):
    if len(tok) < 1 or len(tok) > MAX_NAME:
        return False
    for ch in tok:
        if not ("a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def parse_vector(tokens, arity):
    if len(tokens) != arity:
        return None
    out = []
    for tok in tokens:
        v = parse_int(tok)
        if v is None:
            return None
        if v < MIN_ARG or v > MAX_ARG:
            return None
        out.append(v)
    return out


def parse_range(lo_tok, hi_tok):
    lo = parse_int(lo_tok)
    hi = parse_int(hi_tok)
    if lo is None or hi is None:
        return None
    if lo < MIN_ARG or lo > MAX_ARG or hi < MIN_ARG or hi > MAX_ARG:
        return None
    if lo > hi:
        return None
    return lo, hi
