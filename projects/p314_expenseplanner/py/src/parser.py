"""Command tokenizer and integer validation for ExpensePlanner."""

MAX_ID = 1000000000
MAX_AMOUNT = 1000000000
MAX_DAY = 10000
MAX_K = 1000000
MAX_LIMIT = 1000000000
MAX_CATEGORY_LEN = 20

OPS = {"ADD", "UPDATE", "DELETE", "BUDGET", "QUERY", "TOP", "REPORT", "UNDO", "QUIT"}


def parse_signed_int(text):
    """Return an exact integer or None; decimal syntax only."""
    if not text:
        return None
    sign = 1
    index = 0
    if text[0] == "+" or text[0] == "-":
        if text[0] == "-":
            sign = -1
        index = 1
    if index >= len(text):
        return None
    for char in text[index:]:
        if char < "0" or char > "9":
            return None
    return sign * int(text[index:])


def normalize_category(token, allow_all=False):
    """Validate and canonicalize a category token."""
    if not token:
        return None
    lowered = token.lower()
    if lowered == "all":
        return "ALL" if allow_all else None
    if len(lowered) > MAX_CATEGORY_LEN:
        return None
    first = lowered[0]
    if not (("a" <= first <= "z") or ("0" <= first <= "9")):
        return None
    for char in lowered:
        if ("a" <= char <= "z") or ("0" <= char <= "9"):
            continue
        if char != "_" and char != "-":
            return None
    return lowered


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def _error(code):
    return {"op": "ERROR", "code": code}


def _number(token):
    value = parse_signed_int(token)
    return value


def parse_line(line):
    """Parse one protocol line into a command dictionary."""
    parts = line.split()
    if not parts:
        return {"op": "EMPTY"}
    word = parts[0].upper()
    if word not in OPS:
        return _error("ERR CMD")
    if word == "QUIT":
        if len(parts) != 1:
            return _error("ERR ARG")
        return {"op": "QUIT"}
    if word == "UNDO":
        if len(parts) != 1:
            return _error("ERR ARG")
        return {"op": "UNDO"}
    if word in ("ADD", "UPDATE"):
        if len(parts) != 5:
            return _error("ERR ARG")
        ident = _number(parts[1])
        category = normalize_category(parts[2])
        amount = _number(parts[3])
        day = _number(parts[4])
        if ident is None or category is None or amount is None or day is None:
            return _error("ERR ARG")
        if not in_range(ident, 1, MAX_ID) or not in_range(amount, 0, MAX_AMOUNT):
            return _error("ERR RANGE")
        if not in_range(day, 0, MAX_DAY):
            return _error("ERR RANGE")
        return {"op": word, "id": ident, "category": category,
                "amount": amount, "day": day}
    if word == "DELETE":
        if len(parts) != 2:
            return _error("ERR ARG")
        ident = _number(parts[1])
        if ident is None:
            return _error("ERR ARG")
        if not in_range(ident, 1, MAX_ID):
            return _error("ERR RANGE")
        return {"op": "DELETE", "id": ident}
    if word == "BUDGET":
        if len(parts) != 3:
            return _error("ERR ARG")
        category = normalize_category(parts[1])
        limit = _number(parts[2])
        if category is None or limit is None:
            return _error("ERR ARG")
        if not in_range(limit, 0, MAX_LIMIT):
            return _error("ERR RANGE")
        return {"op": "BUDGET", "category": category, "limit": limit}
    if word == "QUERY":
        if len(parts) != 4:
            return _error("ERR ARG")
        category = normalize_category(parts[1], allow_all=True)
        start = _number(parts[2])
        end = _number(parts[3])
        if category is None or start is None or end is None:
            return _error("ERR ARG")
        if not in_range(start, 0, MAX_DAY) or not in_range(end, 0, MAX_DAY):
            return _error("ERR RANGE")
        if start > end:
            return _error("ERR RANGE")
        return {"op": "QUERY", "category": category,
                "start": start, "end": end}
    if word == "TOP":
        if len(parts) != 4:
            return _error("ERR ARG")
        count = _number(parts[1])
        start = _number(parts[2])
        end = _number(parts[3])
        if count is None or start is None or end is None:
            return _error("ERR ARG")
        if not in_range(count, 1, MAX_K) or not in_range(start, 0, MAX_DAY):
            return _error("ERR RANGE")
        if not in_range(end, 0, MAX_DAY) or start > end:
            return _error("ERR RANGE")
        return {"op": "TOP", "k": count, "start": start, "end": end}
    if word == "REPORT":
        if len(parts) != 3:
            return _error("ERR ARG")
        start = _number(parts[1])
        end = _number(parts[2])
        if start is None or end is None:
            return _error("ERR ARG")
        if not in_range(start, 0, MAX_DAY) or not in_range(end, 0, MAX_DAY):
            return _error("ERR RANGE")
        if start > end:
            return _error("ERR RANGE")
        return {"op": "REPORT", "start": start, "end": end}
    return _error("ERR CMD")
