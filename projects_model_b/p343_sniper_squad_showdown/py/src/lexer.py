"""Line tokenizer and typed decoder for the sniper squad CLI."""

MIN_SKILL = 1
MAX_SKILL = 100
MIN_STEALTH = 0
MAX_STEALTH = 100
MIN_RANGE = 100
MAX_RANGE = 2000
MIN_DISTANCE = 50
MAX_DISTANCE = 2500
MAX_STEPS = 4096
ID_MIN_LEN = 2
ID_MAX_LEN = 20


def tokenize(line):
    """Split a raw input line into whitespace-separated tokens."""
    return [tok for tok in line.strip().split() if tok]


def parse_field(token):
    """Decode one `key=value` token into a (key, value) couple."""
    if "=" not in token:
        return (None, None)
    key, _, value = token.partition("=")
    if not key or not value:
        return (None, None)
    return (key, value)


def decode_fields(tokens):
    """Decode a token list into a dict, rejecting duplicate or bare tokens."""
    fields = {}
    for token in tokens:
        key, value = parse_field(token)
        if key is None or key in fields:
            return None
        fields[key] = value
    return fields


def is_identifier(value):
    """Validate a squad identifier: alnum/underscore, bounded length."""
    if value is None:
        return False
    if len(value) < ID_MIN_LEN or len(value) > ID_MAX_LEN:
        return False
    for ch in value:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z")
                or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def parse_int(value):
    """Decode a plain ASCII integer literal, returning None on failure."""
    if value is None or value == "":
        return None
    body = value[1:] if value[0] in "+-" else value
    if not body or not body.isdigit():
        return None
    try:
        return int(value, 10)
    except ValueError:
        return None


def bounded_int(value, low, high):
    """Decode an integer and enforce an inclusive [low, high] bound."""
    number = parse_int(value)
    if number is None:
        return None
    if number < low or number > high:
        return None
    return number


def canonical_command(tokens):
    """Return the uppercase command verb or None when the line is empty."""
    if not tokens:
        return None
    return tokens[0].upper()


def is_terminator(tokens):
    """Detect the explicit shutdown verbs."""
    if len(tokens) != 1:
        return False
    return tokens[0].upper() in ("EXIT", "QUIT")
