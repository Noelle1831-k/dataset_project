"""Line tokenization and strict scalar parsing for the CLI protocol."""

INT_MIN = -2147483648
INT_MAX = 2147483647

SPEED = 0
AGILITY = 1
ACCURACY = 2
TOTAL = 3

METRIC_KEYS = ("speed", "agility", "accuracy", "total")


def split_line(line):
    """Split one input line into compact whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(token):
    """Parse a complete signed 32-bit integer; return None when malformed."""
    if token is None or token == "":
        return None
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < INT_MIN or value > INT_MAX:
        return None
    return value


def parse_bounded(token, low, high):
    """Parse an integer that must lie inside the inclusive interval."""
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def parse_metric(token, allow_total=True):
    """Map a metric word to its compact index, rejecting unsupported names."""
    limit = len(METRIC_KEYS) if allow_total else TOTAL
    for index in range(limit):
        if token == METRIC_KEYS[index]:
            return index
    return None


def metric_name(index):
    """Return the canonical word for a validated metric index."""
    return METRIC_KEYS[index]


def metric_limit(index):
    """Return the maximum legal value for a component or total metric."""
    return 300 if index == TOTAL else 100


def valid_name(name):
    """Accept short portable identifier-like athlete names."""
    if name is None or len(name) == 0 or len(name) > 31:
        return False
    for ch in name:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True
