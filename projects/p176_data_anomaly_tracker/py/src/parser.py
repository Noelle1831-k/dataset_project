"""Token parsing and validation for the tracker protocol."""

def parse_int(text):
    if text is None or text == "":
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for char in text[start:]:
        if char < "0" or char > "9":
            return None
    value = int(text)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def valid_id(text):
    if text is None or len(text) < 1 or len(text) > 20:
        return False
    for char in text:
        if not (char.isalnum() or char == "_"):
            return False
    return True


def tokenize(line):
    parts = line.strip().split()
    if not parts:
        return None
    return parts


def parse_bounds(parts, indexed):
    if len(parts) != indexed + 2:
        return None
    low = parse_int(parts[indexed])
    high = parse_int(parts[indexed + 1])
    if low is None or high is None or low < 0 or high > 1000000000 or low > high:
        return None
    return (low, high)
