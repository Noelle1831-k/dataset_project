"""Line tokenizer and strict scalar parsers for the analyzer protocol."""


def tokenize(line):
    parts = []
    cur = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r":
            if cur:
                parts.append(cur)
                cur = ""
        else:
            cur += ch
    if cur:
        parts.append(cur)
    return parts


def parse_int(tok):
    if tok is None or len(tok) == 0:
        return None
    body = tok[1:] if (tok[0] == "-" or tok[0] == "+") else tok
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def in_range(value, lo, hi):
    if value is None:
        return False
    return value >= lo and value <= hi


def parse_bounded(tok, lo, hi):
    value = parse_int(tok)
    if not in_range(value, lo, hi):
        return None
    return value


def is_id(tok):
    if tok is None or len(tok) == 0 or len(tok) > 32:
        return False
    for ch in tok:
        if ch < "!" or ch > "~":
            return False
    return True
