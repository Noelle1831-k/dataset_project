"""Token and scalar parsing helpers for the travel line protocol."""


def tokenize(line):
    """Split a physical line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode key=value tokens; return None for malformed or repeated keys."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            return None
        pairs[key] = value
    return pairs


def parse_uint(text, low=0, high=None):
    """Parse an unsigned decimal integer inside inclusive bounds."""
    if text is None or text == "":
        return None
    if not text.isdigit():
        return None
    value = int(text)
    if value < low:
        return None
    if high is not None and value > high:
        return None
    return value


def valid_name(text, low=1, high=20):
    """Validate a compact place or route identifier."""
    if text is None or not (low <= len(text) <= high):
        return False
    for ch in text:
        if not (ch.isalpha() or ch.isdigit() or ch in "_-"):
            return False
    return True


def require_keys(pairs, required, optional=()):
    """Check exact required keys and reject unknown extras."""
    allowed = set(required) | set(optional)
    if any(key not in pairs for key in required):
        return False
    return all(key in allowed for key in pairs)


def parse_command(tokens):
    """Return the uppercase command and payload tokens."""
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]
