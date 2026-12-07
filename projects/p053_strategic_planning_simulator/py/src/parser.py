"""Line tokenizer and argument validation helpers."""

KINDS = ("INF", "ARM", "AIR", "SEA")
STATUS = ("ACTIVE", "RESERVE", "RETIRED")


def tokenize(line):
    return line.strip().split()


def is_alpha_num(text):
    if not text:
        return False
    for ch in text:
        if ch.isalnum() and ord(ch) < 128:
            continue
        return False
    return True


def parse_int(text):
    if not text:
        return None
    start = 0
    if text[0] == "-":
        start = 1
        if len(text) == 1:
            return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    try:
        return int(text)
    except ValueError:
        return None


def parse_word(text, limit):
    if not is_alpha_num(text):
        return None
    if len(text) > limit:
        return None
    return text


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high


def kind_ok(kind):
    return kind in KINDS


def status_ok(status):
    return status in STATUS


def cmd_and_args(line):
    parts = tokenize(line)
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]
