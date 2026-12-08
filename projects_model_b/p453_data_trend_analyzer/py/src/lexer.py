"""Line tokenization and strict scalar decoding for the trend CLI."""

MAX_TOKENS = 8
MAX_ID = 32
MAX_LABEL = 40
PERIOD_MIN = 1
PERIOD_MAX = 1000000000
VALUE_MIN = -1000000000
VALUE_MAX = 1000000000
WINDOW_MAX = 64
TOPK_MIN = 1
TOPK_MAX = 20


def parse_int(text, low, high):
    """Parse a canonical signed decimal integer inside inclusive bounds."""
    if not text:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body or not body.isdigit():
        return None
    if len(body) > 1 and body[0] == "0":
        return None
    if text[0] == "-" and body == "0":
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def valid_name(text):
    """Accept compact identifiers made of letters, digits and _ - . :"""
    if not text or len(text) > MAX_ID:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-.:"):
            return False
    return True


def valid_label(text):
    """Labels are compact printable tokens with a bounded length."""
    if not text or len(text) > MAX_LABEL:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-.:/+"):
            return False
    return True


def tokenize(line):
    """Split a trimmed line and uppercase its command token."""
    stripped = line.strip()
    if not stripped:
        return []
    parts = stripped.split()
    if not parts or len(parts) > MAX_TOKENS:
        return None
    parts[0] = parts[0].upper()
    return parts


def command_arity(cmd):
    """Return the accepted token-count range for a command."""
    table = {
        "REGISTER": (3, 3),
        "APPEND": (4, 4),
        "REMOVE": (2, 3),
        "TREND": (2, 3),
        "RANK": (2, 3),
        "REPORT": (2, 2),
        "ROLLBACK": (2, 2),
        "EXIT": (1, 1),
        "QUIT": (1, 1),
    }
    return table.get(cmd)


def check_shape(tokens):
    """Validate token count without interpreting numeric fields."""
    if tokens is None:
        return "ERR SYNTAX"
    if not tokens:
        return None
    shape = command_arity(tokens[0])
    if shape is None:
        return "ERR CMD"
    low, high = shape
    if len(tokens) < low or len(tokens) > high:
        return "ERR SYNTAX"
    return None
