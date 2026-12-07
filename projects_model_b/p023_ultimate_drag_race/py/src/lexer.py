"""Line tokenizer and typed field validators for the drag-race CLI."""

COMMANDS = ("INIT", "REGISTER", "LOADOUT", "RUN", "ROLLBACK", "LEADERBOARD", "EXIT")


def tokenize(line):
    """Split one raw input line into whitespace tokens."""
    return line.strip().split()


def _valid_key(text):
    if not text or not text[0].isalpha():
        return False
    return all(ch.islower() or ch.isdigit() or ch == "_" for ch in text)


def _valid_value(text):
    return bool(text) and all(
        ch.islower() or ch.isdigit() or ch in "_-" for ch in text
    )


def parse_fields(tokens):
    """Decode key=value tokens into a dict, or return a syntax error."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "SYNTAX"
        key, raw = token.split("=")
        if not _valid_key(key) or not _valid_value(raw):
            return None, "SYNTAX"
        if key in fields:
            return None, "SYNTAX"
        fields[key] = raw
    return fields, None


def decode_int(raw, low, high):
    """Parse a bounded decimal integer; returns (value, error)."""
    if raw is None or raw == "":
        return None, "SYNTAX"
    if not raw.isdigit():
        return None, "BAD_ARG"
    value = int(raw)
    if value < low or value > high:
        return None, "BAD_ARG"
    return value, None


def decode_id(raw):
    """Validate a racer identifier of 1..8 lowercase characters."""
    if raw is None:
        return None, "SYNTAX"
    if len(raw) > 8:
        return None, "BAD_ARG"
    if not all(ch.islower() or ch.isdigit() or ch == "_" for ch in raw):
        return None, "BAD_ARG"
    return raw, None


def exact_keys(fields, required, optional=()):
    """Enforce the exact key set allowed for one command."""
    keys = set(fields)
    allowed = set(required) | set(optional)
    for key in required:
        if key not in keys:
            return "SYNTAX"
    if not keys.issubset(allowed):
        return "SYNTAX"
    return None
