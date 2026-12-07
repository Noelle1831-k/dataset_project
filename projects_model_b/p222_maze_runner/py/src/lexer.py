"""Line tokenizer and strict typed decoders for the maze protocol."""

EXIT_WORDS = ("EXIT", "QUIT")
COMMANDS = frozenset(("INIT", "MOVE", "COLLECT", "UNDO", "STATE",
                      "QUERY", "SCORE", "STATS"))


def is_blank(line):
    """Return True when a raw input line carries no tokens."""
    return len(line.strip()) == 0


def tokenize(line):
    """Split one protocol line into whitespace-free tokens."""
    return line.strip().split()


def split_command(tokens):
    """Return (upper_command, argument_tokens) or (None, []) when malformed."""
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def parse_keyvals(tokens):
    """Decode `key=value` tokens into a dict, or None on syntax trouble."""
    out = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, _, raw = token.partition("=")
        if not key or not raw or key in out:
            return None
        out[key] = raw
    return out


def parse_int(raw, low=None, high=None):
    """Parse a signed decimal integer inside optional inclusive bounds."""
    if raw is None or not isinstance(raw, str):
        return None
    body = raw[1:] if raw[0] in "+-" else raw
    if not body or not body.isdigit():
        return None
    value = int(raw)
    if low is not None and value < low:
        return None
    if high is not None and value > high:
        return None
    return value


def parse_choice(raw, allowed):
    """Decode an enumerated token, returning None for unknown values."""
    if raw is None:
        return None
    for candidate in allowed:
        if raw == candidate or raw.upper() == candidate.upper():
            return candidate
    return None


def reject_unknown_keys(kv, allowed):
    """Return True when any decoded key falls outside the allowed set."""
    for key in kv:
        if key not in allowed:
            return True
    return False
