"""Tokenizer and strict argument parsers for the referee CLI."""

MAX_NAME = 16


def split_tokens(line):
    tokens = []
    buf = ""
    for ch in line:
        if ch in (" ", "\t", "\r", "\n"):
            if buf:
                tokens.append(buf)
                buf = ""
        else:
            buf += ch
    if buf:
        tokens.append(buf)
    return tokens


def upper_word(text):
    out = ""
    for ch in text:
        if "a" <= ch <= "z":
            out += chr(ord(ch) - 32)
        else:
            out += ch
    return out


def is_digits(text):
    if len(text) == 0:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text, lo, hi):
    if not is_digits(text):
        return None
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
        if value > hi:
            return None
    if value < lo or value > hi:
        return None
    return value


def valid_name(text):
    if len(text) == 0 or len(text) > MAX_NAME:
        return False
    for ch in text:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        ok = ok or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return False
    return True
