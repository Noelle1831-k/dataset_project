"""Token decoding and validation for the art-asset line protocol."""

valid_kinds = ("image", "icon", "shape", "layer")


def tokenize(line):
    """Split one command line on whitespace."""
    return line.strip().split()


def parse_fields(tokens, allowed=None):
    """Decode key=value tokens and reject malformed or duplicate keys."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "ERR SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None, "ERR ARG"
        if allowed is not None and key not in allowed:
            return None, "ERR ARG"
        fields[key] = value
    return fields, None


def parse_int(text, low, high):
    """Parse a strictly formed, bounded base-10 integer."""
    if not text:
        return None, "ERR TYPE"
    index = 0
    sign = 1
    if text[0] in "+-":
        if text[0] == "-":
            sign = -1
        index = 1
    if index == len(text):
        return None, "ERR TYPE"
    parsed = 0
    for char in text[index:]:
        if not ("0" <= char <= "9"):
            return None, "ERR TYPE"
        parsed = parsed * 10 + (ord(char) - ord("0"))
        if parsed > 4000000000:
            return None, "ERR RANGE"
    parsed *= sign
    if parsed < low or parsed > high:
        return None, "ERR RANGE"
    return parsed, None


def valid_id(text):
    """Check the compact asset identifier grammar."""
    if not 1 <= len(text) <= 12:
        return False
    for char in text:
        if not (char.isascii() and (char.isalnum() or char in "-_")):
            return False
    return True


def valid_text(text, limit=20):
    """Check a printable, whitespace-free display token."""
    if not 1 <= len(text) <= limit:
        return False
    for char in text:
        if not (32 <= ord(char) <= 126) or char == "=":
            return False
    return True


def valid_kind(text):
    """Check the fixed art-element kind vocabulary."""
    return text in valid_kinds


def get_field(fields, key):
    """Return a field value or None without raising."""
    return fields.get(key)
