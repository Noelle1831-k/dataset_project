"""Line tokenizer and typed token decoders."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,16}$")
NAME_RE = re.compile(r"^[A-Za-z0-9_\-]{1,24}$")
SORT_KEYS = {"id", "minutes", "vocab", "grammar", "progress"}


def split_line(line):
    """Split a raw line into whitespace tokens."""
    return line.strip().split()


def is_id(value):
    """Return True for a legal learner identifier."""
    return bool(ID_RE.fullmatch(value))


def is_name(value):
    """Return True for a legal display name token."""
    return bool(NAME_RE.fullmatch(value))


def to_int(value, low, high):
    """Decode an inclusive bounded integer, or None on failure."""
    text = value[1:] if value.startswith("-") else value
    if not text or not text.isdigit():
        return None
    try:
        number = int(value)
    except ValueError:
        return None
    if number < low or number > high:
        return None
    return number


def decode_pair(token):
    """Decode one key=value option token."""
    if "=" not in token:
        return None
    key, value = token.split("=", 1)
    if not key or not value:
        return None
    return key, value


def decode_options(tokens):
    """Decode all option tokens into a dictionary, or None."""
    options = {}
    for token in tokens:
        pair = decode_pair(token)
        if pair is None:
            return None
        key, value = pair
        if key in options:
            return None
        options[key] = value
    return options


def parse_sort(value):
    """Validate a report sort key."""
    return value if value in SORT_KEYS else None


def parse_direction(value):
    """Validate an ascending or descending direction token."""
    return value if value in ("asc", "desc") else None


def parse_status(value):
    """Validate a learner status token."""
    return value if value in ("active", "paused") else None
