"""Line tokenizer and strict argument parsers."""


def tokenize(line):
    if line is None:
        return []
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(text):
    """Return an int or None. Rejects floats, blanks and overflow."""
    if text is None or text == "":
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value > 2147483647 or value < -2147483648:
        return None
    return value


def parse_positive(text):
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_non_negative(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def parse_percent(text):
    value = parse_int(text)
    if value is None or value < 0 or value > 100:
        return None
    return value


def parse_team(text):
    if text is None:
        return None
    if len(text) == 0 or len(text) > 30:
        return None
    for ch in text:
        if ch.isspace():
            return None
    return text


FIELDS = ("team", "goals", "assists", "shots", "possession")
MUTATIONS = ("ADD", "UPDATE", "DELETE", "GOAL")
COMMANDS = (
    "ADD", "UPDATE", "DELETE", "GOAL", "QUERY", "TOP", "STATS", "UNDO",
)


def is_mutation(name):
    for item in MUTATIONS:
        if item == name:
            return True
    return False


def is_command(name):
    for item in COMMANDS:
        if item == name:
            return True
    return False


def is_field(name):
    for item in FIELDS:
        if item == name:
            return True
    return False


def count_args(argv):
    total = 0
    for _ in argv:
        total += 1
    return total
