"""Token and integer parsing helpers for the line protocol."""

STATUSES = ["plan", "active", "progressing", "done"]
FIELDS = ["title", "priority", "duration", "slot", "progress"]


def parse_int(token):
    """Parse exactly an optionally signed decimal integer, or return None."""
    if token is None or len(token) == 0:
        return None
    start = 0
    if token[0] == "-" or token[0] == "+":
        if len(token) == 1:
            return None
        start = 1
    for i in range(start, len(token)):
        ch = token[i]
        if ch < "0" or ch > "9":
            return None
    return int(token)


def check_range(value, lo, hi):
    return value is not None and lo <= value <= hi


def parse_bounded(token, lo, hi):
    value = parse_int(token)
    if value is None:
        return None, "BAD_INT"
    if not check_range(value, lo, hi):
        return None, "RANGE"
    return value, None


def parse_line(raw):
    text = raw.strip()
    if not text:
        return []
    return text.split()


def is_status(name):
    return name in STATUSES


def is_field(name):
    return name in FIELDS
