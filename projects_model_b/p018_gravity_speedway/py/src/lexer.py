"""Token and field decoding for the Gravity Speedway line protocol."""


def parse_integer(text, minimum, maximum):
    """Parse a strict signed decimal integer within inclusive bounds."""
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for char in text[start:]:
        if char < "0" or char > "9":
            return None
    value = int(text)
    if value < minimum or value > maximum:
        return None
    return value


def valid_identifier(text):
    """Identifiers contain 1..16 alphanumeric, dash, or underscore characters."""
    if not text or len(text) > 16:
        return False
    for char in text:
        if not (char.isalnum() or char in "-_"):
            return False
    return True


def tokenize_line(line):
    """Split one stripped input line into whitespace-delimited tokens."""
    return line.split()


def decode_fields(tokens):
    """Decode key=value tokens, rejecting duplicates and malformed fields."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "ERR SYNTAX"
        key, value = token.split("=")
        if not key or not value or key in fields:
            return None, "ERR SYNTAX"
        fields[key.lower()] = value
    return fields, None


def validate_fields(fields, allowed, required):
    """Check allowed keys and required keys, returning an error code or None."""
    for key in fields:
        if key not in allowed:
            return "ERR BAD_ARG"
    for key in required:
        if key not in fields:
            return "ERR BAD_ARG"
    return None


def canonical_choice(value, choices):
    """Uppercase an enum-like value and return it only when recognized."""
    if value is None:
        return None
    upper = value.upper()
    if upper in choices:
        return upper
    return None
