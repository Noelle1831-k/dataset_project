"""Token, integer and domain validation helpers."""

MAX_ID = 16
MAX_TIME = 1000000
MAX_GAIN = 3000
MAX_INTENSITY = 10000
MAX_OVERLAYS = 64
FILTERS = ("none", "blur", "sepia", "mono", "vivid")
FILTER_WEIGHTS = {
    "none": 0,
    "blur": 200,
    "sepia": 400,
    "mono": 600,
    "vivid": 800,
}


def split_tokens(line):
    return line.split()


def parse_int(text):
    if not text:
        return None
    if text[0] in "+-":
        body = text[1:]
    else:
        body = text
    if not body or not body.isdigit():
        return None
    try:
        return int(text)
    except ValueError:
        return None


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_id(text):
    if not text or len(text) > MAX_ID:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def valid_kind(text):
    return text in ("V", "A")


def valid_filter(text):
    return text in FILTERS


def trunc_div(numerator, denominator):
    if denominator == 0:
        return 0
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def signed_value(text, low, high):
    return parse_bounded(text, low, high)
