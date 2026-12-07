"""Token decoding and range checks for the ExpensePlanner protocol."""

MAX_ID = 1000000000
MAX_CENTS = 1000000000
MAX_STEPS = 1000
MAX_FILTER_LIMIT = 500


def tokenize(line):
    """Split a raw input line into whitespace tokens."""
    return line.strip().split()


def parse_int(text):
    """Decode a base-10 signed integer without exceptions."""
    if not text:
        return None
    if text.startswith("-"):
        body = text[1:]
    else:
        body = text
    if not body or not body.isascii() or not body.isdigit():
        return None
    if len(body) > 12:
        return None
    value = int(body)
    return -value if text.startswith("-") else value


def valid_period(text):
    """Require exactly YYYY-MM with a believable year and month."""
    if len(text) != 7 or text[4] != "-":
        return False
    head = text[:4]
    tail = text[5:]
    if not head.isdigit() or not tail.isdigit():
        return False
    year = int(head)
    month = int(tail)
    return 2000 <= year <= 2100 and 1 <= month <= 12


def normalize_category(text):
    """Validate a category token and return its lowercase canonical form."""
    if not text or len(text) > 24 or not text[0].isalpha():
        return None
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return None
    return text.lower()


def parse_essential(text):
    """Decode the essential flag, accepting only literal 0 or 1."""
    if text == "0":
        return 0
    if text == "1":
        return 1
    return None


def in_range(value, low, high):
    """Return true when value is a non-None integer inside the closed bounds."""
    return value is not None and low <= value <= high


def parse_filter_options(tokens):
    """Decode FILTER key=value tokens into a normalized option mapping."""
    opts = {}
    allowed = {"category", "min", "max", "sort", "order", "limit"}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        if key not in allowed or key in opts or not value:
            return None, key if key else "SYNTAX"
        if key == "category":
            category = normalize_category(value)
            if category is None:
                return None, "category"
            opts[key] = category
        elif key in ("min", "max", "limit"):
            number = parse_int(value)
            if number is None:
                return None, key
            opts[key] = number
        elif key == "sort":
            if value not in ("id", "amount", "day"):
                return None, "sort"
            opts[key] = value
        elif key == "order":
            if value not in ("asc", "desc"):
                return None, "order"
            opts[key] = value
    return opts, None
