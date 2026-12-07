MODES = ("walk", "bike", "drive", "transit")
ID_MAX = 16


def tokenize(line):
    return line.strip().split()


def parse_id(tok):
    if tok is None or len(tok) == 0 or len(tok) > ID_MAX:
        return ("ARGS", "")
    for ch in tok:
        ok = ("A" <= ch <= "Z") or ("a" <= ch <= "z")
        ok = ok or ("0" <= ch <= "9") or ch == "_" or ch == "-"
        if not ok:
            return ("ARGS", "")
    return (None, tok)


def parse_int(tok, lo, hi):
    if tok is None or len(tok) == 0:
        return ("ARGS", 0)
    pos = 0
    if tok[0] == "-" or tok[0] == "+":
        if tok[0] == "-":
            return ("RANGE", 0)
        pos = 1
    if pos >= len(tok):
        return ("ARGS", 0)
    val = 0
    while pos < len(tok):
        ch = tok[pos]
        if ch < "0" or ch > "9":
            return ("ARGS", 0)
        val = val * 10 + (ord(ch) - 48)
        if val > hi:
            return ("RANGE", 0)
        pos += 1
    if val < lo:
        return ("RANGE", 0)
    return (None, val)


def parse_mode(tok):
    for mode in MODES:
        if tok == mode:
            return (None, mode)
    return ("MODE", "")


def mode_or_all(tok):
    if tok == "ALL":
        return (None, "ALL")
    return parse_mode(tok)


def cmd_word(tok):
    if tok is None:
        return ""
    out = ""
    for ch in tok:
        if "a" <= ch <= "z":
            out += chr(ord(ch) - 32)
        else:
            out += ch
    return out
