"""Line tokenizer and validation helpers for the recovery tracker."""

PLANS = ("cardiac", "ortho", "neuro", "resp")
NUM_FIELDS = ("age", "adh", "phy", "fol", "score")
TEXT_FIELDS = ("name", "plan")
OPS = ("lt", "le", "eq", "ge", "gt")
KINDS = ("adh", "phy", "fol")


def tokenize(line):
    """Split a command line on arbitrary whitespace."""
    parts = line.split()
    return parts


def is_int(text):
    """Return True when text is an optionally negative decimal integer."""
    if text is None or text == "":
        return False
    i = 0
    if text[0] == "-" or text[0] == "+":
        i = 1
        if len(text) == 1:
            return False
    while i < len(text):
        if text[i] < "0" or text[i] > "9":
            return False
        i += 1
    return True


def to_int(text):
    """Parse a validated integer token, returning None on failure."""
    if not is_int(text):
        return None
    sign = 1
    i = 0
    if text[0] == "-":
        sign = -1
        i = 1
    elif text[0] == "+":
        i = 1
    acc = 0
    while i < len(text):
        acc = acc * 10 + (ord(text[i]) - 48)
        i += 1
    return sign * acc


def in_range(value, low, high):
    """Inclusive range predicate used by every validated field."""
    if value is None:
        return False
    return low <= value and value <= high


def valid_plan(token):
    for plan in PLANS:
        if plan == token:
            return True
    return False


def valid_kind(token):
    for kind in KINDS:
        if kind == token:
            return True
    return False


def valid_op(token):
    for op in OPS:
        if op == token:
            return True
    return False


def valid_num_field(token):
    for field in NUM_FIELDS:
        if field == token:
            return True
    return False


def valid_text_field(token):
    for field in TEXT_FIELDS:
        if field == token:
            return True
    return False


def valid_id(token):
    """Ids are non-empty tokens without separators or sigils."""
    if token is None or token == "":
        return False
    for ch in token:
        if ch == " " or ch == "\t":
            return False
        if ch == "*" or ch == "?":
            return False
    return True


def compare(left, op, right):
    """Apply a comparison operator to two integers."""
    if op == "lt":
        return left < right
    if op == "le":
        return left <= right
    if op == "eq":
        return left == right
    if op == "ge":
        return left >= right
    if op == "gt":
        return left > right
    return False
