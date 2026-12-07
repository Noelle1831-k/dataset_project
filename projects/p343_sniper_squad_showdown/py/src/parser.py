"""Line tokenizer and scalar validators for the tactical engine."""

RIFLES = ("M24", "AWM", "SR25")
APPROACHES = ("STEALTH", "ASSAULT")


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    cleaned = line.strip()
    if cleaned == "":
        return []
    parts = []
    buf = ""
    for ch in cleaned:
        if ch == " " or ch == "\t":
            if buf != "":
                parts.append(buf)
                buf = ""
        else:
            buf += ch
    if buf != "":
        parts.append(buf)
    return parts


def parse_int(text):
    """Strict signed integer parse; returns (ok, value)."""
    if text is None or text == "":
        return (False, 0)
    body = text
    sign = 1
    i = 0
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        i = 1
        if len(body) == 1:
            return (False, 0)
    total = 0
    while i < len(body):
        c = body[i]
        if c < "0" or c > "9":
            return (False, 0)
        total = total * 10 + (ord(c) - 48)
        if total > 100000000:
            return (False, 0)
        i += 1
    return (True, sign * total)


def parse_range(text, low, high):
    """Parse an integer and enforce an inclusive range."""
    ok, value = parse_int(text)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def is_ident(text):
    """Identifiers start with a letter or underscore, max 12 characters."""
    if text is None or text == "":
        return False
    if len(text) > 12:
        return False
    head = text[0]
    if not (("a" <= head <= "z") or ("A" <= head <= "Z") or head == "_"):
        return False
    for ch in text[1:]:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def is_mission(text):
    """Mission names allow digits anywhere but stay at most 16 characters."""
    if text is None or text == "" or len(text) > 16:
        return False
    for ch in text:
        if ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_":
            continue
        return False
    return True


def in_set(text, allowed):
    """Membership test used for rifle and approach enumeration checks."""
    for entry in allowed:
        if entry == text:
            return True
    return False
