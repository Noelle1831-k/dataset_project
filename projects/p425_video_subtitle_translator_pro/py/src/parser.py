"""Tokenizer and strict argument validators for the line protocol."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
LANGS = ("en", "es", "fr", "de")
MAX_TEXT = 120
MAX_DIGITS = 12


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if not token:
        return None
    body = token
    if body[0] == "-":
        body = body[1:]
    if not body or len(body) > MAX_DIGITS:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    return value


def parse_index(token):
    value = parse_int(token)
    if value is None:
        return None
    if value < 0 or value > 255:
        return None
    return value


def valid_id(token):
    if not token or len(token) > 16:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def valid_lang(token):
    for code in LANGS:
        if code == token:
            return True
    return False


def valid_text(text):
    if not text or len(text) > MAX_TEXT:
        return False
    for ch in text:
        code = ord(ch)
        if code < 32 or code > 126:
            return False
        if ch == "|":
            return False
    return True


def parse_text(tokens, start):
    if start >= len(tokens):
        return None
    text = " ".join(tokens[start:])
    if not valid_text(text):
        return None
    return text
