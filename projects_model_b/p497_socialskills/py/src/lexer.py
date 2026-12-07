"""Lexical decoding and strict, range-aware integer validation."""
SKILLS = ("COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE")
TRACKS = ("CAREER", "FRIENDS", "FAMILY")
COMMANDS = ("REGISTER", "PRACTICE", "GOAL", "REPORT", "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT")


def tokenize(line):
    """Split a protocol line without accepting implicit fields."""
    return line.strip().split()


def command_of(parts):
    """Return the normalized command word, or an empty string."""
    return parts[0].upper() if parts else ""


def parse_int(token, low, high):
    """Decode a base-10 integer only when the complete token is numeric."""
    if not token:
        return None
    body = token[1:] if token.startswith("-") else token
    if not body or not body.isdigit():
        return None
    try:
        value = int(token)
    except ValueError:
        return None
    return value if low <= value <= high else None


def parse_word(token):
    """Accept compact protocol identifiers and display names."""
    if not token or len(token) > 32:
        return None
    if not all(ch.isalnum() or ch in "_-" for ch in token):
        return None
    return token


def parse_skill(token):
    """Return a canonical skill or None for an unknown spelling."""
    value = token.upper()
    return value if value in SKILLS else None


def parse_track(token):
    """Return a canonical learning track or None."""
    value = token.upper()
    return value if value in TRACKS else None


def expect_count(parts, count):
    """Guard command arity before argument decoding."""
    return len(parts) == count
