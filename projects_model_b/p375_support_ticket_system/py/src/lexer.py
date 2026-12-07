"""Tokenizer and primitive validators for the support-ticket line protocol."""

COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "INSPECT", "EXIT", "QUIT"}
CATEGORIES = {"billing", "technical", "account", "feature", "other"}
STATUSES = {"OPEN", "WORKING", "ESCALATED", "RESOLVED", "CLOSED"}


def parse_line(line):
    tokens = line.split()
    if not tokens:
        return None, None, "EMPTY"
    cmd = tokens[0].upper()
    if cmd not in COMMANDS:
        return cmd, None, "COMMAND"
    pairs = {}
    for token in tokens[1:]:
        if "=" not in token:
            return cmd, None, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            return cmd, None, "SYNTAX"
        pairs[key.lower()] = value
    return cmd, pairs, None


def decode_int(raw):
    if raw is None or not raw.isdigit():
        return None
    if len(raw) > 9:
        return None
    return int(raw)


def valid_code(raw, limit):
    if raw is None or len(raw) < 1 or len(raw) > limit:
        return False
    for ch in raw:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def valid_id(raw):
    return valid_code(raw, 12)


def valid_agent(raw):
    return raw if valid_code(raw, 10) else None


def valid_priority(raw):
    value = decode_int(raw)
    return value if value is not None and 1 <= value <= 5 else None


def valid_category(raw):
    return raw if raw in CATEGORIES else None


def valid_status(raw):
    return raw if raw in STATUSES else None
