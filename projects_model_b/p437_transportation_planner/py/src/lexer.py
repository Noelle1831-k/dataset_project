"""Line tokenizer and typed decoders for the planner line protocol."""

MAX_LINE_LEN = 2048
ID_MAX_LEN = 12
ID_CHARS = frozenset("abcdefghijklmnopqrstuvwxyz0123456789_")
LOWER_WORD = frozenset("abcdefghijklmnopqrstuvwxyz")
MODES = ("BUS", "TRAIN", "CAR", "WALK", "BIKE")


def is_verb(word):
    """Return True when the word is an all-upper-case command verb."""
    if not word:
        return False
    for ch in word:
        if ch < "A" or ch > "Z":
            return False
    return True


def is_key(word):
    """Keys are short lower-case words."""
    if not word or len(word) > 16:
        return False
    for ch in word:
        if ch not in LOWER_WORD:
            return False
    return True


def tokenize(line):
    """Split one raw line into (verb, fields, err); fields keep input order."""
    text = line.strip()
    if len(text) > MAX_LINE_LEN:
        return None, None, "BAD_SYNTAX"
    parts = text.split()
    verb = parts[0]
    if not is_verb(verb):
        return None, None, "BAD_SYNTAX"
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return None, None, "BAD_SYNTAX"
        key, value = token.split("=", 1)
        if not is_key(key) or not value:
            return None, None, "BAD_SYNTAX"
        if key in fields:
            return None, None, "BAD_SYNTAX"
        fields[key] = value
    return verb, fields, None


def decode_int(raw, low, high):
    """Decode a bounded decimal integer without float round-trips."""
    if not raw:
        return None, "BAD_VALUE"
    digits = raw[1:] if raw[0] == "-" else raw
    if not digits:
        return None, "BAD_VALUE"
    for ch in digits:
        if ch < "0" or ch > "9":
            return None, "BAD_VALUE"
    value = int(raw)
    if value < low or value > high:
        return None, "BAD_VALUE"
    return value, None


def decode_id(raw):
    """Decode a route identifier (lower-case alnum/underscore, letter first)."""
    if not raw or len(raw) > ID_MAX_LEN:
        return None, "BAD_VALUE"
    if raw[0] not in LOWER_WORD:
        return None, "BAD_VALUE"
    for ch in raw:
        if ch not in ID_CHARS:
            return None, "BAD_VALUE"
    return raw, None


def decode_mode(raw):
    """Decode a supported transport mode."""
    if raw in MODES:
        return raw, None
    return None, "UNKNOWN_MODE"


def decode_choice(raw, options, code):
    """Decode an enumerated keyword, reporting the caller's error code."""
    if raw in options:
        return raw, None
    return None, code


def decode_fields(fields, schema):
    """Decode every provided field in input order, stopping at the first error."""
    values = {}
    for key, raw in fields.items():
        spec = schema.get(key)
        if spec is None:
            return None, "BAD_KEY"
        kind = spec[0]
        if kind == "int":
            value, err = decode_int(raw, spec[1], spec[2])
        elif kind == "id":
            value, err = decode_id(raw)
        elif kind == "choice":
            value, err = decode_choice(raw, spec[1], spec[2])
        else:
            value, err = decode_mode(raw)
        if err is not None:
            return None, err
        values[key] = value
    return values, None


def missing_required(fields, required):
    """Report the first absent required field name, or None."""
    for key in required:
        if key not in fields:
            return key
    return None
