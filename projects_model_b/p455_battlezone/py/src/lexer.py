"""Line tokenization, typed decoders and syntax validation."""

COMMANDS = {"INIT", "REGISTER", "MOVE", "FIRE", "FILTER", "UNDO", "REPORT", "EXIT", "QUIT"}
KINDS = ("light", "medium", "heavy")


def split_line(raw):
    """Split a raw input line into whitespace tokens."""
    text = raw.strip()
    if not text:
        return []
    return text.split()


def parse_key_values(tokens, allowed):
    """Decode key=value arguments, rejecting duplicates and unknown keys."""
    args = {}
    for token in tokens[1:]:
        if "=" not in token:
            return None, "BAD_SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key not in allowed or key in args:
            return None, "BAD_ARG"
        args[key] = value
    return args, None


def decode_args(tokens, allowed, required):
    """Decode arguments and ensure all required keys are present."""
    args, err = parse_key_values(tokens, allowed)
    if err is not None:
        return None, err
    for key in required:
        if key not in args:
            return None, "BAD_ARG"
    return args, None


def parse_int(text, low, high):
    """Parse a bounded base-10 integer or return None."""
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        return None
    if value < low or value > high:
        return None
    return value


def parse_ident(text):
    """Validate a compact tank identifier."""
    if text is None or len(text) == 0 or len(text) > 32:
        return None
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return None
    return text


def parse_kind(text):
    """Normalize and validate a tank kind."""
    kind = (text or "").lower()
    return kind if kind in KINDS else None


def parse_bool(text):
    """Decode the canonical true/false booleans."""
    value = (text or "").lower()
    if value == "true":
        return True
    if value == "false":
        return False
    return None
