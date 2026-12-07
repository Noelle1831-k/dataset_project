"""Line tokenising and argument validation for the converter protocol."""
import re

MAX_NAME_LEN = 16
NAME_RE = re.compile(r"^[a-z0-9_]{1,16}$")
STR_RE = re.compile(r"^[A-Za-z0-9_.:/-]{1,16}$")
INT_RE = re.compile(r"^-?[0-9]{1,9}$")

FORMATS = ("csv", "tsv", "json", "xml")
TYPES = ("int", "str", "bool")
INT_LIMIT = 1000000000


def tokenize(line):
    """Split one protocol line on arbitrary ASCII whitespace."""
    return line.split()


def valid_name(tok):
    return bool(NAME_RE.match(tok))


def valid_format(tok):
    return tok in FORMATS


def valid_type(tok):
    return tok in TYPES


def parse_index(tok):
    """Non-negative row index; None for anything that is not plain digits."""
    if not tok or not tok.isdigit():
        return None
    if len(tok) > 12:
        return None
    return int(tok)


def parse_k(tok):
    """Bounded non-negative count used by TOP and UNDO."""
    val = parse_index(tok)
    if val is None or val > 1000000:
        return None
    return val


def is_null(tok):
    return tok == "NULL"


def coerce_cell(raw, ctype):
    """Canonical cell token for a column type, or None when uncoercible."""
    if raw == "NULL":
        return "NULL"
    if ctype == "int":
        if not INT_RE.match(raw):
            return None
        val = int(raw)
        if val < -INT_LIMIT or val > INT_LIMIT:
            return None
        return str(val)
    if ctype == "bool":
        low = raw.lower()
        if low in ("1", "true"):
            return "1"
        if low in ("0", "false"):
            return "0"
        return None
    if ctype == "str":
        if raw == "NULL" or not STR_RE.match(raw):
            return None
        return raw
    return None
