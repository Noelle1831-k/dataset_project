"""Line tokenizer and strict scalar decoders for the NoteFlow protocol."""

MAX_ID = 24
MAX_TITLE = 48
MAX_TOKEN = 96


def tokenize(raw):
    """Split one protocol line and reject control or oversized tokens."""
    text = raw.strip()
    if not text:
        return []
    parts = text.split()
    if len(parts) > 12:
        raise ValueError("BAD_SYNTAX")
    for part in parts:
        if len(part) > MAX_TOKEN:
            raise ValueError("BAD_SYNTAX")
        for char in part:
            if ord(char) < 33 or ord(char) > 126:
                raise ValueError("BAD_SYNTAX")
    return parts


def parse_id(value):
    """Validate an identifier and return it unchanged."""
    if not 1 <= len(value) <= MAX_ID:
        raise ValueError("BAD_ID")
    first = value[0]
    if not (first.isascii() and (first.isalnum())):
        raise ValueError("BAD_ID")
    for char in value:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            raise ValueError("BAD_ID")
    return value


def parse_text(value, code="BAD_VALUE"):
    """Validate a compact title or label."""
    if not 1 <= len(value) <= MAX_TITLE:
        raise ValueError(code)
    for char in value:
        if ord(char) < 33 or ord(char) > 126 or char == "=":
            raise ValueError(code)
    return value


def parse_int(value, minimum=None, maximum=None):
    """Decode a base-10 integer without relying on platform integer quirks."""
    if not value:
        raise ValueError("BAD_VALUE")
    index = 0
    negative = False
    if value[0] in "+-":
        negative = value[0] == "-"
        index = 1
    if index >= len(value):
        raise ValueError("BAD_VALUE")
    total = 0
    for char in value[index:]:
        if char < "0" or char > "9":
            raise ValueError("BAD_VALUE")
        total = total * 10 + (ord(char) - 48)
        if total > 1000000000:
            raise ValueError("BAD_VALUE")
    number = -total if negative else total
    if minimum is not None and number < minimum:
        raise ValueError("BAD_VALUE")
    if maximum is not None and number > maximum:
        raise ValueError("BAD_VALUE")
    return number


def split_pair(token):
    """Split one key=value token into its two non-empty pieces."""
    if "=" not in token:
        raise ValueError("BAD_SYNTAX")
    key, value = token.split("=", 1)
    if not key or not value or not key.isascii() or not key.islower():
        raise ValueError("BAD_SYNTAX")
    return key, value
