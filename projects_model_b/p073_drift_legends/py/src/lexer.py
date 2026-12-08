"""Tokenization and strict primitive decoding for the drift protocol."""

COMMANDS = ("REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT")


def split_line(line):
    """Split a protocol line into a command and its field tokens."""
    parts = line.strip().split()
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]


def parse_fields(tokens):
    """Decode unique key=value tokens; malformed syntax yields None."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            return None
        fields[key] = value
    return fields


def require_fields(fields, wanted):
    """Return ARG when optional/extra keys do not match the command schema."""
    if fields is None or set(fields) != set(wanted):
        return "ARG"
    return None


def parse_int(raw, low, high):
    """Parse an in-range decimal integer without accepting signs."""
    if not raw or any(char < "0" or char > "9" for char in raw):
        return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def parse_word(raw, limit=16):
    """Accept a bounded identifier made of letters, digits and underscores."""
    if not raw or len(raw) > limit:
        return None
    for char in raw:
        if not (("a" <= char <= "z") or ("A" <= char <= "Z")
                or ("0" <= char <= "9") or char == "_"):
            return None
    return raw
