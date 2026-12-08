"""Token decoding and strict input validation for the predictor CLI."""

STRATEGIES = ("AGGRO", "BALANCED", "DEFENSIVE")


def tokenize(line):
    """Return whitespace-separated tokens from a raw protocol line."""
    return line.strip().split()


def is_identifier(text):
    """Accept a compact ASCII player handle."""
    if not 1 <= len(text) <= 16:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def is_game_code(text):
    """Accept an uppercase game code of two to eight characters."""
    if not 2 <= len(text) <= 8:
        return False
    for ch in text:
        if not ("A" <= ch <= "Z" or ch.isascii() and ch.isdigit()):
            return False
    return True


def is_strategy(text):
    """Check strategy membership without normalizing case."""
    return text in STRATEGIES


def parse_number(text):
    """Decode a non-negative decimal integer, rejecting signs and junk."""
    if not text or not text.isascii() or not text.isdigit():
        return None
    try:
        value = int(text, 10)
    except ValueError:
        return None
    return value


def checked_number(text, low, high):
    """Return (value, error-code) for a bounded numeric field."""
    value = parse_number(text)
    if value is None:
        return None, "ARG"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def checked_identifier(text):
    """Validate an identifier and translate failure into protocol shape."""
    return text if is_identifier(text) else None


def command_shape(tokens):
    """Determine a command's exact arity, including optional top_k."""
    if not tokens:
        return False
    name = tokens[0]
    if name in ("EXIT", "QUIT"):
        return len(tokens) == 1
    if name == "REGISTER":
        return len(tokens) == 5
    if name == "RECORD":
        return len(tokens) == 4
    if name == "PREDICT":
        return len(tokens) == 3
    if name in ("INSPECT", "STATS"):
        return len(tokens) == 2
    if name == "ROLLBACK":
        return len(tokens) == 2
    if name == "LEADERBOARD":
        return len(tokens) in (2, 3)
    return False
