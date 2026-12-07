"""Token and scalar parsing helpers for the Virus Protector protocol."""

STATUS_DETECTED = "DETECTED"
STATUS_QUARANTINED = "QUARANTINED"
STATUS_REMOVED = "REMOVED"
VALID_STATUSES = (STATUS_DETECTED, STATUS_QUARANTINED, STATUS_REMOVED)


def tokenize(line):
    return line.strip().split()


def is_valid_id(text):
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def is_valid_name(text):
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-./"):
            return False
    return True


def parse_int(text):
    if len(text) == 0:
        return False, 0
    start = 0
    if text[0] == "-" or text[0] == "+":
        start = 1
    if start == len(text):
        return False, 0
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return False, 0
    return True, int(text)


def parse_severity(text):
    ok, value = parse_int(text)
    if not ok or value < 1 or value > 5:
        return None
    return value


def parse_size(text):
    ok, value = parse_int(text)
    if not ok or value < 0 or value > 1000000000:
        return None
    return value


def parse_status(text):
    upper = text.upper()
    if upper == "ALL":
        return "ALL"
    if upper in VALID_STATUSES:
        return upper
    return None


def parse_limit(text):
    ok, value = parse_int(text)
    if not ok or value < 0 or value > 100:
        return None
    return value
