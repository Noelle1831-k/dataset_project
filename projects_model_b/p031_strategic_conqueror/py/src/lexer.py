"""Strict line tokenizer and bounded integer decoders for the war-room CLI."""
STOP_WORDS = ("EXIT", "QUIT")

SPECS = {
    "INIT": (("regions", "gold", "troops"), ("capacity",)),
    "MARCH": (("region", "troops"), ()),
    "RECRUIT": (("troops",), ()),
    "ROLLBACK": (("steps",), ()),
    "FILTER": ((), ("terrain", "owner", "min_value", "max_defense", "sort", "order", "top")),
    "REPORT": ((), ()),
}


def ascii_int(text):
    """Validate an optional-sign base-ten integer without Python int()."""
    if not text:
        return False
    body = text[1:] if text[0] in "+-" else text
    if not body:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text):
    """Decode a strict integer token, returning None for malformed forms."""
    if not ascii_int(text):
        return None
    sign = -1 if text[0] == "-" else 1
    body = text[1:] if text[0] in "+-" else text
    try:
        value = int(body)
    except ValueError:
        return None
    return sign * value


def parse_fields(tokens):
    """Split key=value tokens into a lowercase-key dictionary."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "ERR SYNTAX"
        key, value = token.split("=")
        key = key.lower()
        if not key or not value:
            return None, "ERR SYNTAX"
        if key in fields:
            return None, "ERR ARG_DUP"
        fields[key] = value
    return fields, None


def decode_line(line):
    """Return command, raw fields, and a syntax error string when invalid."""
    tokens = line.split()
    if not tokens:
        return None, None, None
    command = tokens[0].upper()
    spec = SPECS.get(command)
    if spec is None:
        return command, None, "ERR CMD"
    fields, err = parse_fields(tokens[1:])
    if err is not None:
        return None, None, err
    required, optional = spec
    for key in fields:
        if key not in required and key not in optional:
            return None, None, "ERR ARG_KEY"
    for key in required:
        if key not in fields:
            return None, None, "ERR ARG_MISSING"
    return command, fields, None


def int_field(fields, key, default, low, high):
    """Decode one bounded integer field, preserving absent defaults."""
    if key not in fields:
        return default, None
    value = parse_int(fields[key])
    if value is None:
        return None, "ERR ARG_TYPE"
    if value < low or value > high:
        return None, "ERR ARG_RANGE"
    return value, None


def enum_field(fields, key, default, allowed):
    """Decode a case-insensitive textual enum into its canonical token."""
    raw = fields.get(key, default)
    token = raw.lower()
    if token not in allowed:
        return None, "ERR ARG_VALUE"
    return token, None
