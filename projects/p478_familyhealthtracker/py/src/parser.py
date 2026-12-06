"""Token and scalar parsing helpers for the family health protocol."""

RESERVED_IDS = ("ALL", "TOP")


def tokenize(line):
    return line.strip().split()


def is_member_id(text):
    if not (1 <= len(text) <= 16):
        return False
    if text in RESERVED_IDS:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def is_event_id(text):
    if not (1 <= len(text) <= 12):
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def is_person_name(text):
    if not (1 <= len(text) <= 16):
        return False
    if not text[0].isalpha():
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(text):
    if not text:
        return None
    body = text
    if body[0] in "+-":
        body = body[1:]
    if not body or len(body) > 9:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def parse_command(line):
    parts = tokenize(line)
    return parts


def require_count(parts, count):
    return len(parts) == count
