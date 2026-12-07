"""Line tokenizer, key=value decoding and typed integer validation."""

MAX_LINE = 512
MAX_TOKENS = 16
ID_MAX = 16
NAME_MAX = 24
INT64_MIN = -(2 ** 63)
INT64_MAX = 2 ** 63 - 1

LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
DIGITS = "0123456789"
KEY_CHARS = "abcdefghijklmnopqrstuvwxyz"
ID_EXTRA = DIGITS + "_"
NAME_EXTRA = DIGITS + "_-."


def tokenize(line):
    """Split a raw protocol line into whitespace-separated tokens."""
    if len(line) > MAX_LINE:
        return "E_SYNTAX", []
    tokens = line.split()
    if not tokens or len(tokens) > MAX_TOKENS:
        return "E_SYNTAX", []
    return "OK", tokens


def split_pair(token):
    """Split one key=value token, rejecting malformed or non-ascii values."""
    if token.count("=") != 1:
        return "E_SYNTAX", "", ""
    key, value = token.split("=", 1)
    if not key or not value:
        return "E_SYNTAX", "", ""
    for char in key:
        if char not in KEY_CHARS:
            return "E_SYNTAX", "", ""
    for char in value:
        if not (char.isascii() and char.isprintable()):
            return "E_SYNTAX", "", ""
    return "OK", key, value


def collect_pairs(tokens):
    """Decode a token list into a dict, rejecting duplicate keys."""
    pairs = {}
    for token in tokens:
        code, key, value = split_pair(token)
        if code != "OK":
            return code, None
        if key in pairs:
            return "E_SYNTAX", None
        pairs[key] = value
    return "OK", pairs


def decode_int(text):
    """Strict base-10 int64 decode returning (code, value)."""
    if not text:
        return "E_TYPE", 0
    body = text[1:] if text[0] == "-" else text
    if not (body.isascii() and body.isdigit()) or not body:
        return "E_TYPE", 0
    value = int(text)
    if value < INT64_MIN or value > INT64_MAX:
        return "E_RANGE", 0
    return "OK", value


def valid_id(text):
    """Identifiers are 1..16 chars, letter first, then letters/digits/_."""
    if not 1 <= len(text) <= ID_MAX:
        return False
    if text[0] not in LETTERS:
        return False
    return all(char in LETTERS or char in ID_EXTRA for char in text[1:])


def valid_name(text):
    """Display names are 1..24 chars, letter first, no whitespace."""
    if not 1 <= len(text) <= NAME_MAX:
        return False
    if text[0] not in LETTERS:
        return False
    return all(char in LETTERS or char in NAME_EXTRA for char in text[1:])


def missing_keys(pairs, required):
    """Return the required keys absent from a decoded pair dict."""
    return [key for key in required if key not in pairs]


def is_comment(line):
    """True for blank lines and hash-prefixed comments."""
    stripped = line.strip()
    return not stripped or stripped.startswith("#")
