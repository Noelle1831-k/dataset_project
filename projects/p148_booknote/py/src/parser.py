"""Tokenizing and strict validation helpers for the BookNote protocol."""

MAX_ID_LEN = 16
MAX_TOKEN_LEN = 32
MAX_PAGES = 20000
MAX_WORDS = 100000
MAX_CHAPTER = 999

KINDS = ("text", "highlight", "audio", "image")
KIND_WEIGHT = {"text": 1, "highlight": 3, "audio": 5, "image": 2}


class ParseError(Exception):
    """A validation failure carrying a stable protocol error code."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def is_digit(ch):
    return "0" <= ch <= "9"


def is_letter(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def tokenize(line):
    return line.split()


def valid_id(tok):
    if len(tok) < 1 or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if not (is_letter(ch) or is_digit(ch) or ch == "_" or ch == "-"):
            return False
    return True


def valid_token(tok):
    if len(tok) < 1 or len(tok) > MAX_TOKEN_LEN:
        return False
    for ch in tok:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def parse_uint(tok, lo, hi, code):
    if len(tok) < 1 or len(tok) > 9:
        raise ParseError(code)
    for ch in tok:
        if not is_digit(ch):
            raise ParseError(code)
    value = int(tok)
    if value < lo or value > hi:
        raise ParseError(code)
    return value


def require_id(tok):
    if not valid_id(tok):
        raise ParseError("BAD_ID")
    return tok


def require_token(tok):
    if not valid_token(tok):
        raise ParseError("BAD_TOKEN")
    return tok


def kind_weight(kind):
    return KIND_WEIGHT.get(kind, -1)


def note_score(chapter, kind, words):
    weight = kind_weight(kind)
    if weight < 0:
        return -1
    return words * weight + chapter * 10
