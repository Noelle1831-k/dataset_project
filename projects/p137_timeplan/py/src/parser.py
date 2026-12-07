"""Token and integer parsing helpers for the TimePlan protocol."""

MIN_INT = -1000000000
MAX_INT = 1000000000
MAX_TASKS = 256
MAX_HISTORY = 4096


def tokenize(line):
    """Split a protocol line into trimmed tokens."""
    text = line.strip()
    if len(text) == 0:
        return []
    return text.split()


def parse_int(token):
    """Parse one strict signed decimal integer, or return None."""
    if len(token) == 0:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
        if start == len(token):
            return None
    for index in range(start, len(token)):
        char = token[index]
        if char < "0" or char > "9":
            return None
    value = int(token)
    if value < MIN_INT or value > MAX_INT:
        return None
    return value


def parse_fields(tokens, begin, count, minimum, maximum):
    """Parse a fixed-length run of bounded integers."""
    if len(tokens) != begin + count:
        return None
    values = []
    for offset in range(count):
        value = parse_int(tokens[begin + offset])
        if value is None or value < minimum or value > maximum:
            return None
        values.append(value)
    return values


def valid_id(value):
    """IDs are positive and bounded for deterministic indexing."""
    return value is not None and 1 <= value <= 1000000


def valid_mode(mode):
    """Only the three documented list modes are accepted."""
    lowered = mode.lower()
    return lowered in ("all", "open", "done")


def parse_range(tokens):
    """Return an optional inclusive deadline range or an error marker."""
    if len(tokens) == 2:
        return (0, MAX_INT)
    if len(tokens) != 4:
        return None
    low = parse_int(tokens[2])
    high = parse_int(tokens[3])
    if low is None or high is None:
        return None
    if low < 0 or high < low or high > MAX_INT:
        return None
    return (low, high)
