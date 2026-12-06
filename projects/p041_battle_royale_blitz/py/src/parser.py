"""Line tokenizer and validated integer/argument parsing helpers."""

DIGITS = "0123456789"


def tokenize(line):
    parts = []
    cur = ""
    for ch in line.strip():
        if ch == " " or ch == "\t":
            if cur:
                parts.append(cur)
                cur = ""
        else:
            cur += ch
    if cur:
        parts.append(cur)
    return parts


def is_int_token(tok):
    if not tok:
        return False
    body = tok
    if body[0] == "-" or body[0] == "+":
        body = body[1:]
    if not body:
        return False
    for ch in body:
        if ch not in DIGITS:
            return False
    return True


def parse_int(tok):
    if not is_int_token(tok):
        return None
    val = int(tok)
    if val < -1000000000 or val > 1000000000:
        return None
    return val


def parse_id(tok):
    if not tok or len(tok) > 32:
        return None
    for ch in tok:
        if ch == " " or ch == "\t":
            return None
    return tok


def parse_cmd(line):
    toks = tokenize(line)
    if not toks:
        return None, []
    name = toks[0].upper()
    return name, toks[1:]


def need_args(args, count):
    return len(args) == count


def in_range(val, lo, hi):
    return val is not None and lo <= val <= hi


def bad_args():
    return "ERR BAD_ARGS"


def err(code):
    return "ERR " + code


def fmt_row(tag, *fields):
    out = tag
    for f in fields:
        out += " " + str(f)
    return out
