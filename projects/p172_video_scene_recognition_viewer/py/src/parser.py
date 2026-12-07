"""Token and scalar validation helpers for the line protocol."""

def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()

def is_ident(text):
    if not text or len(text) > 12:
        return False
    first = text[0]
    if not (first.isalpha() and first.isascii()):
        return False
    for ch in text[1:]:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True

def is_title(text):
    if not text or len(text) > 20:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True

def parse_int(text, low, high):
    if not text or len(text) > 12:
        return None
    start = 0
    if text[0] == "-":
        start = 1
    if start == len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value

def upper(token):
    return token.upper()
