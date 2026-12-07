DESTINATIONS = ("LOCAL", "EXTERNAL", "CLOUD")
FREQUENCIES = ("DAILY", "WEEKLY", "MONTHLY")
UPDATE_FIELDS = ("NAME", "DEST", "FREQ", "PRIORITY", "SIZE")


def parse_line(line):
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def parse_int(text, low, high):
    if not text:
        return None, "ERR SYNTAX"
    start = 1 if text[0] in "+-" else 0
    digits = text[start:]
    if not digits or not digits.isdigit():
        return None, "ERR SYNTAX"
    value = int(text)
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


def parse_enum(text, allowed):
    upper = text.upper()
    if upper not in allowed:
        return None, "ERR RANGE"
    return upper, None


def parse_name(text):
    if len(text) < 1 or len(text) > 24:
        return None, "ERR RANGE"
    return text, None


def require_args(args, count):
    if len(args) != count:
        return "ERR SYNTAX"
    return None
