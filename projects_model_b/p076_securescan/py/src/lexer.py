"""SecureScan line tokenizer and bounded scalar decoders."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
TARGET_RE = re.compile(r"^[A-Za-z0-9._/-]{1,24}$")
OPERATORS = (">=", "<=", ">", "<", "=")


def tokenize(line):
    """Split a raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def valid_id(token):
    return token is not None and ID_RE.match(token) is not None


def valid_target(token):
    return token is not None and TARGET_RE.match(token) is not None


def parse_int(token, low, high):
    """Decode a bounded non-negative base-10 integer, or None."""
    if token is None or len(token) == 0 or len(token) > 12:
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token, 10)
    if value < low or value > high:
        return None
    return value


def split_kv(token):
    """Split `key=value`; return (key, value) or None for malformed tokens."""
    if "=" not in token:
        return None
    key, _, value = token.partition("=")
    if not key or not value or "=" in value:
        return None
    return key, value


def split_predicate(token):
    """Split a FILTER term into (field, operator, value)."""
    cut = -1
    op = ""
    for candidate in OPERATORS:
        idx = token.find(candidate)
        if idx > 0 and (cut < 0 or idx < cut):
            cut = idx
            op = candidate
    if cut < 0:
        return None
    field = token[:cut]
    value = token[cut + len(op):]
    if not field or not value:
        return None
    return field, op, value


def parse_key(token):
    """Return (base, value) for the first `=` in a token, without validation."""
    return token.partition("=")[0], token.partition("=")[2]
