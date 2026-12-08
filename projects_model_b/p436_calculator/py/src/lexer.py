"""Strict line lexer: tokenizing, numeric decoding and literal validation."""
from __future__ import annotations

MAX_TOKEN_LEN = 96
VALUE_LIMIT = 10 ** 15
BIG_VALUE_LIMIT = 10 ** 18


def tokenize(line):
    """Split a protocol line into tokens; None for blank, [] for oversize."""
    stripped = line.strip()
    if not stripped:
        return None
    tokens = []
    for part in stripped.split():
        if len(part) > MAX_TOKEN_LEN:
            return []
        tokens.append(part)
    return tokens


def is_int_token(tok):
    """True when the token is a canonical base-10 integer literal."""
    if not tok:
        return False
    neg = tok[0] == "-"
    body = tok[1:] if neg else tok
    if not body or len(body) > 19:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    if len(body) > 1 and body[0] == "0":
        return False
    return True


def parse_int(tok, limit=BIG_VALUE_LIMIT):
    """Decode a bounded integer token into an (ok, value) pair."""
    if not is_int_token(tok):
        return False, 0
    body = tok[1:] if tok[0] == "-" else tok
    value = int(body)
    if tok[0] == "-":
        value = -value
    if value > limit or value < -limit:
        return False, 0
    return True, value


def parse_uint(tok, limit=BIG_VALUE_LIMIT):
    """Decode a non-negative integer token into an (ok, value) pair."""
    if not is_int_token(tok) or tok[0] == "-":
        return False, 0
    value = int(tok)
    if value > limit:
        return False, 0
    return True, value


def ascii_letter(ch):
    """True for an ASCII letter only, keeping validation locale-free."""
    return "a" <= ch <= "z" or "A" <= ch <= "Z"


def ascii_digit(ch):
    """True for an ASCII decimal digit only."""
    return "0" <= ch <= "9"


def valid_name(tok):
    """A slot name is 1..24 chars, starts alpha/underscore, alnum or underscore."""
    if not tok or len(tok) > 24:
        return False
    if not (ascii_letter(tok[0]) or tok[0] == "_"):
        return False
    for ch in tok[1:]:
        if not (ascii_letter(ch) or ascii_digit(ch) or ch == "_"):
            return False
    return True


def valid_kind(tok, kinds):
    """Kind tokens are upper-case tags drawn from the domain kind table."""
    if not tok or tok not in kinds:
        return False
    for ch in tok:
        if ch < "A" or ch > "Z":
            return False
    return True


def split_pair(tok, sep=":"):
    """Split a compound token into exactly two non-empty halves."""
    if sep not in tok:
        return None
    left, right = tok.split(sep, 1)
    if not left or not right or sep in right:
        return None
    return left, right
