"""Line tokenizer and primitive validation helpers."""

MEDIUMS = ("LIT", "MUS", "ART", "FILM")
INT_LIMIT = 1000000000


def tokenize(line):
    return line.split()


def parse_int(tok):
    if tok is None or tok == "":
        return (False, 0)
    s = tok
    i = 0
    sign = 1
    if s[0] == "-":
        sign = -1
        i = 1
    elif s[0] == "+":
        i = 1
    if i >= len(s):
        return (False, 0)
    total = 0
    while i < len(s):
        c = s[i]
        if c < "0" or c > "9":
            return (False, 0)
        total = total * 10 + (ord(c) - 48)
        if total > INT_LIMIT:
            return (False, 0)
        i += 1
    return (True, sign * total)


def is_word(tok, maxlen):
    if tok is None or len(tok) == 0 or len(tok) > maxlen:
        return False
    for c in tok:
        if "a" <= c <= "z" or "A" <= c <= "Z" or "0" <= c <= "9":
            continue
        if c == "-" or c == "_":
            continue
        return False
    return True


def is_medium(tok):
    return tok in MEDIUMS


def is_star(tok):
    return tok == "*"


def valid_year(v):
    return 1000 <= v <= 2100


def valid_score(v):
    return 0 <= v <= 100
