"""Line tokenization and strict scalar decoding for the tracker protocol."""

MAX_TOKENS = 7
MAX_TOKEN_LEN = 30
MAX_ID_LEN = 16
MAX_NAME_LEN = 24
MAX_CATEGORY_LEN = 16
MAX_MINUTE = 1_000_000
MAX_BUDGET = 1_000_000
MAX_ROLLBACK = 10_000
MAX_LEADERBOARD = 1_000


def split_line(line):
    """Return the whitespace-separated tokens, or None for a blank line."""
    text = line.strip()
    if not text:
        return []
    tokens = text.split()
    if len(tokens) > MAX_TOKENS:
        return None
    if any(len(token) > MAX_TOKEN_LEN for token in tokens):
        return None
    return tokens


def _ascii_alnum(ch):
    return ("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9")


def _safe_char(ch):
    return _ascii_alnum(ch) or ch in "_-."


def token_shape(token, limit, allow_period):
    """Validate a non-empty identifier-like token using ASCII characters."""
    if not token or len(token) > limit:
        return False
    for ch in token:
        if allow_period:
            if not _safe_char(ch):
                return False
        elif not (_ascii_alnum(ch) or ch == "_" or ch == "-"):
            return False
    return True


def valid_id(token):
    return token != "ALL" and token_shape(token, MAX_ID_LEN, False)


def valid_category(token):
    return token != "ALL" and token_shape(token, MAX_CATEGORY_LEN, False)


def valid_name(token):
    return token_shape(token, MAX_NAME_LEN, True)


def parse_uint(token, limit):
    """Decode a base-10 unsigned integer, rejecting signs and overflow."""
    if not token or not token.isascii():
        return None
    if any(ch < "0" or ch > "9" for ch in token):
        return None
    if len(token) > 12:
        return None
    value = 0
    for ch in token:
        value = value * 10 + (ord(ch) - 48)
    if value > limit:
        return None
    return value


def decode_command(tokens):
    """Return (command, arguments) with a canonical uppercase command."""
    if not tokens:
        return "", []
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return command, []
    if not command.isascii() or not command.isupper():
        return "", []
    return command, tokens[1:]
