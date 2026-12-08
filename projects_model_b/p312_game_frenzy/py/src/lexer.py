"""Line tokenizer and strict scalar decoders for the arena protocol."""
MAX_ID_LEN = 16
INT64_MAX = 9223372036854775807


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def normalize_command(token):
    """Return an upper-case command name or an empty string for bad tokens."""
    if not token or not token.isalpha():
        return ""
    return token.upper()


def valid_id(value):
    """Fighter identifiers are 1..16 letters/digits plus '_' or '-'."""
    if not value or len(value) > MAX_ID_LEN:
        return False
    if not value[0].isalpha():
        return False
    for char in value:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def parse_kv(tokens):
    """Decode `key=value` tokens, rejecting bare or duplicate arguments."""
    args = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "BAD_SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value:
            return None, "BAD_SYNTAX"
        if key in args:
            return None, "DUP_ARG"
        args[key] = value
    return args, None


def parse_int(text, low, high):
    """Parse a bounded decimal integer without accepting float notation."""
    if text is None or text == "":
        return None, "BAD_ARG"
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None, "BAD_ARG"
    try:
        value = int(text, 10)
    except ValueError:
        return None, "BAD_ARG"
    if value < low or value > high:
        return None, "OUT_OF_RANGE"
    return value, None


def check_keys(args, required, allowed):
    """Validate argument presence and reject unknown keys."""
    for key in required:
        if key not in args:
            return "MISSING_ARG"
    for key in args:
        if key not in allowed:
            return "BAD_ARG"
    return None
