"""Line tokenizer and strict value decoders for StaffMaster."""
import re

MAX_LINE = 240
_ID_RE = re.compile(r"^[a-z0-9_]+$")
_TASK_RE = re.compile(r"^[a-z0-9_]+$")


class Token:
    def __init__(self, command, kv, keys):
        self.command = command
        self.kv = kv
        self.keys = keys


def split_line(line):
    """Return normalized tokens or None for a blank/too-long line."""
    text = line.strip()
    if not text:
        return None
    if len(text) > MAX_LINE:
        return "ERR SYNTAX"
    raw = text.split()
    command = raw[0].upper()
    kv = {}
    order = []
    for item in raw[1:]:
        if item.count("=") != 1:
            return "ERR SYNTAX"
        key, val = item.split("=", 1)
        key = key.lower()
        if not key or not val or key in kv or not _ID_RE.match(key):
            return "ERR SYNTAX"
        kv[key] = val
        order.append(key)
    return Token(command, kv, order)


def as_int(value, low, high):
    """Strict decimal integer with an inclusive range."""
    if value is None or len(value) > 12:
        return None
    if value.startswith("+"):
        body = value[1:]
    elif value.startswith("-"):
        body = value[1:]
    else:
        body = value
    if not body or not body.isdigit():
        return None
    number = int(value)
    if number < low or number > high:
        return None
    return number


def as_id(value, low=8, high=32):
    if value is None or len(value) < low or len(value) > high:
        return None
    return value if _ID_RE.match(value) else None


def as_task(value):
    if value is None or len(value) < 1 or len(value) > 24:
        return None
    return value if _TASK_RE.match(value) else None


def as_role(value):
    return value if value in ("engineer", "sales", "support") else None


def only_keys(token, allowed):
    return all(k in allowed for k in token.keys)


def require_keys(token, required):
    return all(k in token.kv for k in required)
