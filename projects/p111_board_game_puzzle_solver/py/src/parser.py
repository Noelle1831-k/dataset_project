"""Line tokenizer and strict integer argument parsing."""

MAX_ABS = 1000000


def tokenize(line):
    return line.strip().split()


def parse_int(tok):
    if not tok:
        return (False, 0)
    sign = 1
    start = 0
    if tok[0] == "-" or tok[0] == "+":
        if tok[0] == "-":
            sign = -1
        start = 1
    if start >= len(tok):
        return (False, 0)
    value = 0
    for idx in range(start, len(tok)):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_ABS:
            return (False, 0)
    return (True, sign * value)


def parse_dims(toks):
    if len(toks) != 2:
        return (False, 0, 0)
    ok_r, rows = parse_int(toks[0])
    ok_c, cols = parse_int(toks[1])
    if not ok_r or not ok_c:
        return (False, 0, 0)
    return (True, rows, cols)


def parse_cell(toks):
    if len(toks) != 2:
        return (False, 0, 0)
    ok_r, r = parse_int(toks[0])
    ok_c, c = parse_int(toks[1])
    if not ok_r or not ok_c:
        return (False, 0, 0)
    return (True, r, c)


def parse_value(toks, index):
    if index >= len(toks):
        return (False, 0)
    ok, value = parse_int(toks[index])
    if not ok:
        return (False, 0)
    return (True, value)
