"""Line tokenizing and strict argument validation helpers."""

MAX_DATASETS = 16
MAX_TOKENS = 64
MAX_ADD = 20
MAX_HISTORY = 64
MAX_K = 64
ID_LEN = 12
TOKEN_LEN = 16
METRICS = ("jaccard", "cosine", "dice")


def is_alnum(ch):
    """ASCII-only alphanumeric check, never locale or unicode dependent."""
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def is_valid_id(text):
    if len(text) < 1 or len(text) > ID_LEN:
        return False
    for ch in text:
        if not (is_alnum(ch) or ch == "_"):
            return False
    return True


def is_valid_token(text):
    if len(text) < 1 or len(text) > TOKEN_LEN:
        return False
    for ch in text:
        if not (is_alnum(ch) or ch == "_"):
            return False
    return True


def parse_uint(text):
    """Parse a non-negative decimal integer without sign or float syntax."""
    if len(text) < 1 or len(text) > 6:
        return None
    value = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - ord("0"))
    return value


def parse_metric(text):
    for name in METRICS:
        if text == name:
            return name
    return None


def valid_tokens(tokens):
    if len(tokens) < 1 or len(tokens) > MAX_ADD:
        return False
    for token in tokens:
        if not is_valid_token(token):
            return False
    return True


def split_line(line):
    """Whitespace tokenizer mirroring the C/JS implementations."""
    return line.split()
