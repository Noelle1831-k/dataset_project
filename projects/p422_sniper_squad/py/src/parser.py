"""Line tokenizing and strict integer/name validation for Sniper Squad."""

MAX_TOKEN = 16


def tokens(line):
    parts = line.strip().split()
    if len(parts) > MAX_TOKEN:
        return []
    return parts


def parse_int(text):
    """Strict signed integer: optional '-', digits only, no leading zeros."""
    if text is None or len(text) == 0 or len(text) > 9:
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if len(body) == 0 or len(body) > 8:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    if body[0] == "0" and len(body) > 1:
        return None
    return sign * int(body)


def in_range(value, lo, hi):
    if value is None:
        return False
    return lo <= value <= hi


def parse_name(text):
    if text is None or len(text) == 0 or len(text) > 16:
        return None
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return None
    return text


def parse_uplabel(text):
    if text is None or len(text) == 0 or len(text) > 12:
        return None
    for ch in text:
        if not ("A" <= ch <= "Z" or "0" <= ch <= "9"):
            return None
    return text


def need_argc(toks, count):
    return len(toks) == count
