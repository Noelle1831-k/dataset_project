import re

ID_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,15}$")
COMMAND_ARITY = {
    "INIT": (0, 1),
    "ADD": (5, 5),
    "UPDATE": (3, 3),
    "DELETE": (1, 1),
    "UNDO": (0, 0),
    "QUERY": (1, 1),
    "LIST": (1, 1),
    "TOP": (1, 1),
    "STATS": (0, 0),
    "QUIT": (0, 0),
}


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def valid_id(text):
    return bool(text) and ID_PATTERN.match(text) is not None


def parse_int(text):
    if text is None or text == "":
        return None, "ARG"
    pos = 0
    sign = 1
    if text[0] in "+-":
        sign = -1 if text[0] == "-" else 1
        pos = 1
    if pos == len(text):
        return None, "ARG"
    digits = 0
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None, "ARG"
        value = value * 10 + (ord(ch) - 48)
        digits += 1
        pos += 1
    if digits == 0:
        return None, "ARG"
    return sign * value, None


def parse_range(text, low, high):
    value, error = parse_int(text)
    if error is not None:
        return None, error
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def parse_field(text):
    field = text.lower()
    if field not in ("tier", "enemy", "skill", "time"):
        return None, "ARG"
    return field, None


def field_range(field):
    if field == "tier":
        return 1, 5
    if field == "enemy" or field == "skill":
        return 1, 1000
    return 1, 300


def parse_command(tokens):
    if not tokens:
        return None, "SYNTAX"
    command = tokens[0].upper()
    if command not in COMMAND_ARITY:
        return None, "SYNTAX"
    low, high = COMMAND_ARITY[command]
    count = len(tokens) - 1
    if count < low or count > high:
        return None, "SYNTAX"
    return command, None


def parse_tier_spec(text):
    if text.upper() == "ALL":
        return 0, None
    return parse_range(text, 1, 5)
