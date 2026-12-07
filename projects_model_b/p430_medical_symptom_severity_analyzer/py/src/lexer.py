"""Token decoding and strict lexical validation for the line protocol."""
def tokenize(line):
    return line.strip().split()

def ascii_word(text, limit=16):
    if not 1 <= len(text) <= limit:
        return None
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z")):
            return None
    return text.lower()

def ascii_id(text):
    if not 1 <= len(text) <= 16:
        return None
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "-_")):
            return None
    return text

def parse_int(text, low, high):
    if not text.isascii() or not text.isdigit():
        return None
    value = int(text)
    if not low <= value <= high:
        return None
    return value

def command_token(text):
    if not 1 <= len(text) <= 12:
        return None
    return text.upper() if text.isascii() and text.isalpha() else None
