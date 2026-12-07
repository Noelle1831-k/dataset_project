ROLES = ("TANK", "DPS", "SUPPORT")


def split_line(line):
    """Return whitespace tokens for a meaningful input line."""
    text = line.strip()
    if not text:
        return None
    return text.split()


def parse_int(token, low, high):
    """Strict decimal parser shared by all integer command arguments."""
    if not token:
        return None
    start = 0
    if token[0] in ("+", "-"):
        start = 1
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_role(token):
    """Roles are intentionally case-sensitive for protocol parity."""
    for role in ROLES:
        if token == role:
            return role
    return None


def parse_command(token):
    return token.upper()


def is_all(token):
    return token == "ALL"
