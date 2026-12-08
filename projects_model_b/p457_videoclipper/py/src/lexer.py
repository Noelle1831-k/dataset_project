"""Token splitting and strict scalar decoding for the CLI protocol."""

WORD_MIN = 1
WORD_MAX = 16
ALLOWED_WORD = frozenset(
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-"
)
SORT_KEYS = ("len", "start", "end", "priority", "score", "id")
ORDERS = ("asc", "desc")


def split_tokens(line):
    """Split one input line on ASCII whitespace."""
    return line.strip().split()


def decode_int(token):
    """Decode optional-minus decimal text, returning None on bad syntax."""
    if not token:
        return None
    body = token[1:] if token[0] == "-" else token
    if not body or any(ch < "0" or ch > "9" for ch in body):
        return None
    try:
        return int(token, 10)
    except ValueError:
        return None


def decode_word(token):
    """Validate a short domain word without normalization."""
    if token is None or len(token) < WORD_MIN or len(token) > WORD_MAX:
        return None
    if any(ch not in ALLOWED_WORD for ch in token):
        return None
    return token


def is_sort_key(token):
    return token in SORT_KEYS


def is_order(token):
    return token in ORDERS


def decode_limit(token, maximum=100):
    value = decode_int(token)
    if value is None or value < 1 or value > maximum:
        return None
    return value


def decode_revision(token, current):
    value = decode_int(token)
    if value is None or value < 0 or value > current:
        return None
    return value
