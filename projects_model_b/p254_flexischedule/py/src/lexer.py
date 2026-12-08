"""Token decoding and strict validation for the FlexiSchedule line protocol."""

ALLOWED = {
    "REGISTER": {"id", "title", "priority", "duration", "window", "category", "status"},
    "UPDATE": {"id", "title", "priority", "duration", "window", "category", "status"},
    "REMOVE": {"id"},
    "ROLLBACK": {"steps"},
    "FILTER": {"category", "status", "priority", "priority_min", "priority_max", "window", "min_slack"},
    "LEADERBOARD": {"metric", "k", "category", "status"},
    "REPORT": set(),
    "EXIT": set(),
    "QUIT": set(),
}


class ParseError(Exception):
    """A recoverable protocol error carrying a canonical error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_pairs(parts):
    """Decode unique key=value tokens; reject malformed or duplicate keys."""
    pairs = {}
    for token in parts:
        if token.count("=") != 1:
            raise ParseError("E_SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise ParseError("E_SYNTAX")
        pairs[key] = value
    return pairs


def parse_int(text, low=0, high=10**9):
    """Parse an unsigned decimal bounded integer without float conversion."""
    if not text or not text.isdigit():
        raise ParseError("E_VALUE")
    value = int(text)
    if value < low or value > high:
        raise ParseError("E_VALUE")
    return value


def parse_window(text):
    """Parse a half-open minute window `start-end`."""
    if text.count("-") != 1:
        raise ParseError("E_VALUE")
    left, right = text.split("-")
    start, end = parse_int(left, 0, 1440), parse_int(right, 0, 1440)
    if start >= end:
        raise ParseError("E_VALUE")
    return start, end


def parse_enum(text, choices):
    """Match one exact uppercase domain token."""
    if text not in choices:
        raise ParseError("E_VALUE")
    return text


def parse_title(text):
    """Validate a compact task title (no whitespace or pipe separators)."""
    if not 1 <= len(text) <= 24 or any(not (c.isalnum() or c in "_-") for c in text):
        raise ParseError("E_VALUE")
    return text


def tokenize(line):
    """Split and validate one line, returning (command, pairs, error)."""
    parts = line.split()
    if not parts:
        return None, {}, None
    command = parts[0].upper()
    if command not in ALLOWED:
        return command, {}, "E_SYNTAX"
    try:
        pairs = parse_pairs(parts[1:])
        unknown = set(pairs) - ALLOWED[command]
        if unknown:
            raise ParseError("E_SYNTAX")
        return command, pairs, None
    except ParseError as exc:
        return command, {}, exc.code


def need(pairs, *keys):
    """Require every listed key exactly once."""
    if any(key not in pairs for key in keys):
        raise ParseError("E_ARGS")
