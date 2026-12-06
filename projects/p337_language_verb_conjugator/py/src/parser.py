"""Line tokenizer and primitive argument validators for the conjugator."""

TENSES = ("pres", "pret", "fut", "impf", "subj")
PERSONS = ("1s", "2s", "3s", "1p", "2p", "3p")
GROUPS = ("ar", "er", "ir", "irr")
LANGS = ("es", "fr", "it", "pt")


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def _lower_len(tok, lo, hi):
    if tok is None:
        return False
    if len(tok) < lo or len(tok) > hi:
        return False
    for ch in tok:
        if ch < "a" or ch > "z":
            return False
    return True


def is_id(tok):
    """Identifier: starts with a lowercase letter, then letters/digits/_."""
    if tok is None or len(tok) < 1 or len(tok) > 16:
        return False
    first = tok[0]
    if first < "a" or first > "z":
        return False
    for ch in tok[1:]:
        low = ch >= "a" and ch <= "z"
        digit = ch >= "0" and ch <= "9"
        if not low and not digit and ch != "_":
            return False
    return True


def is_word(tok, lo=1, hi=24):
    """Lowercase alphabetic token of bounded length."""
    return _lower_len(tok, lo, hi)


def is_lang(tok):
    return tok in LANGS


def is_group(tok):
    return tok in GROUPS


def is_tense(tok):
    return tok in TENSES


def is_person(tok):
    return tok in PERSONS


def parse_int(tok, lo, hi):
    """Manual non-negative decimal parse; None when malformed or out of range."""
    if tok is None or len(tok) == 0:
        return None
    total = 0
    for ch in tok:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > hi:
            return None
    if total < lo:
        return None
    return total


def find_index(tok, table):
    """Linear scan of a fixed vocabulary; -1 when the token is absent."""
    idx = 0
    while idx < len(table):
        if table[idx] == tok:
            return idx
        idx += 1
    return -1


def is_key(tok):
    return tok == "stem" or tok == "inf" or tok == "group"
