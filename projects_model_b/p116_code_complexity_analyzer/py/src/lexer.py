"""Line tokenization and strict scalar decoding."""

COMMANDS = {
    "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
    "INSPECT", "LEADERBOARD", "REPORT",
}


def is_identifier(text):
    """Accept a short portable identifier."""
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def parse_line(line):
    """Return (normalized command, fields, error code)."""
    tokens = line.split()
    if not tokens:
        return "", {}, None
    raw = tokens[0]
    cmd = "EXIT" if raw == "QUIT" else raw
    if cmd == "EXIT":
        return cmd, {}, (None if len(tokens) == 1 else "ARG")
    if cmd not in COMMANDS:
        return "", {}, "UNKNOWN"
    fields = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return "", {}, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return "", {}, "SYNTAX"
        fields[key] = value
    return cmd, fields, None


def parse_int(text, low, high):
    """Decode an unsigned decimal in a closed range."""
    if not text or any(ch < "0" or ch > "9" for ch in text):
        return None, "ARG"
    if len(text) > 1 and text[0] == "0":
        return None, "ARG"
    try:
        value = int(text)
    except ValueError:
        return None, "ARG"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def reject_extra(fields, allowed):
    """Reject keys outside an allow-list."""
    for key in fields:
        if key not in allowed:
            return "ARG"
    return None
