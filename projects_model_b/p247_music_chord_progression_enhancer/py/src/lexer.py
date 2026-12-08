"""Tokenizer and typed validators for the chord CLI."""

ROOTS = ("C", "D", "E", "F", "G", "A", "B")
QUALITIES = ("maj", "min", "sus4", "min7", "dom7", "dim7")
FILTER_KEYS = ("root", "quality", "min_beats", "max_beats", "sort", "limit")


class CommandError(Exception):
    """A recoverable protocol error carrying a canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a protocol line while preserving its argument order."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_id(token):
    """Validate and normalize a chord identifier."""
    if not 1 <= len(token) <= 16:
        raise CommandError("ERR BAD_ID")
    normalized = token.upper()
    for char in normalized:
        if not ("A" <= char <= "Z" or "0" <= char <= "9" or char == "_"):
            raise CommandError("ERR BAD_ID")
    return normalized


def parse_root(token):
    """Return a canonical natural-note root."""
    root = token.upper()
    if root not in ROOTS:
        raise CommandError("ERR BAD_ROOT")
    return root


def parse_quality(token):
    """Return a canonical chord quality."""
    quality = token.lower()
    if quality not in QUALITIES:
        raise CommandError("ERR BAD_QUALITY")
    return quality


def parse_int(token, low, high, error_code):
    """Decode a bounded base-10 integer without accepting signs."""
    if not token.isascii() or not token.isdigit():
        raise CommandError(error_code)
    value = int(token, 10)
    if value < low or value > high:
        raise CommandError(error_code)
    return value


def parse_beats(token):
    return parse_int(token, 1, 16, "ERR BAD_BEATS")


def parse_kv(tokens, allowed):
    """Parse unique key=value tokens into a dictionary."""
    values = {}
    for token in tokens:
        if token.count("=") != 1:
            raise CommandError("ERR BAD_FILTER")
        key, raw = token.split("=", 1)
        if key not in allowed or key in values or raw == "":
            raise CommandError("ERR BAD_FILTER")
        values[key] = raw
    return values


def parse_filter(tokens):
    """Validate filter tokens and coerce their typed values."""
    raw = parse_kv(tokens, FILTER_KEYS)
    result = {}
    if "root" in raw:
        result["root"] = parse_root(raw["root"])
    if "quality" in raw:
        result["quality"] = parse_quality(raw["quality"])
    for key in ("min_beats", "max_beats"):
        if key in raw:
            result[key] = parse_int(raw[key], 1, 16, "ERR BAD_FILTER")
    if "sort" in raw:
        if raw["sort"] not in ("id", "score"):
            raise CommandError("ERR BAD_FILTER")
        result["sort"] = raw["sort"]
    if "limit" in raw:
        result["limit"] = parse_int(raw["limit"], 1, 50, "ERR BAD_LIMIT")
    low = result.get("min_beats", 1)
    high = result.get("max_beats", 16)
    if low > high:
        raise CommandError("ERR BAD_FILTER")
    return result
