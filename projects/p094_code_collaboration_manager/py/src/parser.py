"""Token helpers shared by every command handler."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
PATH_CHARS = ID_CHARS + "/."


def tokenize(line):
    return line.strip().split()


def is_int_token(tok):
    if not tok:
        return False
    idx = 1 if tok[0] == "-" else 0
    if idx >= len(tok):
        return False
    while idx < len(tok):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return False
        idx += 1
    return True


def parse_int(tok):
    if not is_int_token(tok):
        return None
    return int(tok, 10)


def in_range(tok, low, high):
    """Parse a token and check  low <= value <= high ; None on failure."""
    value = parse_int(tok)
    if value is None or value < low or value > high:
        return None
    return value


def valid_text(tok, limit, allowed):
    if not tok or len(tok) > limit:
        return False
    for ch in tok:
        if ch not in allowed:
            return False
    return True


def valid_id(tok):
    return valid_text(tok, 16, ID_CHARS)


def valid_path(tok):
    return valid_text(tok, 48, PATH_CHARS)


def expect(tokens, count):
    """Return True when the token list has exactly count entries."""
    return len(tokens) == count
