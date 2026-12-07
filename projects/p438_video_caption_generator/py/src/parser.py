"""Line tokenizer plus integer, identifier and caption-text validation."""

import re

ID_MAX = 16
LANG_MIN = 2
LANG_MAX = 3
TEXT_MAX = 200
WORD_MAX = 40
DUR_MIN = 1000
DUR_MAX = 36000000
BASE_MIN = 0
BASE_MAX = 10000
SEG_MIN_MS = 100
INT_LIMIT = 10 ** 12

_ID_RE = re.compile(r"[A-Za-z0-9][A-Za-z0-9_]{0,15}")
_LANG_RE = re.compile(r"[a-z]{2,3}")
_WORD_RE = re.compile(r"[A-Za-z0-9']{1,24}")


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(tok):
    """Parse an optionally signed decimal integer, or None when malformed."""
    if not tok:
        return None
    body = tok
    sign = 1
    if tok[0] == "-":
        sign = -1
        body = tok[1:]
    elif tok[0] == "+":
        body = tok[1:]
    if not body or not body.isdigit():
        return None
    value = int(body) * sign
    if value > INT_LIMIT or value < -INT_LIMIT:
        return None
    return value


def parse_ranged(tok, lo, hi):
    """Parse an integer constrained to [lo, hi]; None if absent or outside."""
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def valid_id(tok):
    if not tok:
        return False
    return _ID_RE.fullmatch(tok) is not None


def valid_lang(tok):
    if not tok:
        return False
    return _LANG_RE.fullmatch(tok) is not None


def valid_word(tok):
    if not tok:
        return False
    return _WORD_RE.fullmatch(tok) is not None


def parse_words(tokens):
    """Validate and normalise caption words into one single-spaced string."""
    if not tokens:
        return None
    if len(tokens) > WORD_MAX:
        return None
    parts = []
    total = 0
    for tok in tokens:
        if not valid_word(tok):
            return None
        total += len(tok)
        parts.append(tok)
    total += len(parts) - 1
    if total > TEXT_MAX:
        return None
    return " ".join(parts)


def parse_selector(tok):
    """Language selector for LIST: either '*' or a valid language tag."""
    if tok == "*":
        return "*"
    if valid_lang(tok):
        return tok
    return None
