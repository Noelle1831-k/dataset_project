"""Line tokenizer and integer argument validators for the drift engine."""

MAX_INT = 1000000000


def tokenize(line):
    trimmed = line.strip()
    if len(trimmed) == 0:
        return []
    parts = []
    start = None
    for i in range(len(trimmed)):
        ch = trimmed[i]
        if ch == " " or ch == "\t":
            if start is not None:
                parts.append(trimmed[start:i])
                start = None
        else:
            if start is None:
                start = i
    if start is not None:
        parts.append(trimmed[start:])
    return parts


def parse_int(tok):
    if tok is None:
        return None
    n = len(tok)
    if n == 0:
        return None
    i = 0
    sign = 1
    if tok[0] == "-":
        sign = -1
        i = 1
    elif tok[0] == "+":
        i = 1
    if i >= n:
        return None
    val = 0
    digits = 0
    while i < n:
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        if val > MAX_INT:
            return None
        digits += 1
        i += 1
    if digits == 0:
        return None
    return sign * val


def in_range(val, lo, hi):
    if val is None:
        return False
    if val < lo:
        return False
    if val > hi:
        return False
    return True


def parse_word(tok, max_len):
    if tok is None:
        return None
    size = len(tok)
    if size == 0 or size > max_len:
        return None
    for i in range(size):
        ch = tok[i]
        if ch < "!" or ch > "~":
            return None
    return tok


def parse_id(tok):
    val = parse_int(tok)
    if not in_range(val, 1, 999999):
        return None
    return val
