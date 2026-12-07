TYPES = ("HOTEL", "RESTAURANT", "WATER", "SPA", "ANY")


def tokenize(line):
    return line.strip().split()


def parse_int(tok, lo, hi):
    if tok is None or tok == "":
        return None
    start = 1 if tok[0] in "+-" else 0
    if start == len(tok):
        return None
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def parse_type(tok):
    for name in TYPES[:4]:
        if tok == name:
            return name
    return None


def parse_pref(tok):
    for name in TYPES:
        if tok == name:
            return name
    return None


def command_of(tok):
    if tok is None:
        return None
    if tok in ("INIT", "BUILD", "GUEST", "STEP", "UNDO", "REPORT", "RANK", "QUIT"):
        return tok
    return None


def arity(tokens, exact, minimum=None):
    if minimum is not None:
        return len(tokens) >= minimum
    return len(tokens) == exact
