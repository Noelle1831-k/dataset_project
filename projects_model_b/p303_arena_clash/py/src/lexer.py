"""Line tokenizer and strict scalar validation for the arena protocol."""

class LexError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Return command, argument map and optional error code."""
    parts = line.strip().split()
    if not parts:
        return "", {}, None
    cmd = parts[0].upper()
    if not cmd or any(ch < "A" or ch > "Z" for ch in cmd):
        return cmd, {}, "SYNTAX"
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return cmd, {}, "SYNTAX"
        key, value = token.split("=")
        if not key or not value:
            return cmd, {}, "SYNTAX"
        key = key.lower()
        if key in args:
            return cmd, {}, "DUPLICATE_KEY"
        args[key] = value
    return cmd, args, None


def check_keys(args, required, optional=()):
    """Validate required and permitted argument names."""
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            return "UNKNOWN_KEY"
    for key in required:
        if key not in args:
            return "ARGS"
    return None


def parse_int(raw, low, high):
    """Decode a bounded base-10 integer, returning (value, error)."""
    try:
        value = int(raw)
    except (TypeError, ValueError):
        return None, "BAD_INT"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def parse_choice(raw, choices):
    """Return a normalized enum token or a BAD_CHOICE diagnostic."""
    value = raw.lower()
    if value not in choices:
        return None, "BAD_CHOICE"
    return value, None


def valid_slug(raw, maximum=16):
    """Accept compact lowercase identifiers used for heroes in the arena."""
    if not raw or len(raw) > maximum:
        return False
    for ch in raw:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True
