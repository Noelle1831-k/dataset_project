"""Line tokenizer and typed scalar decoders for the TimeOptimizer protocol."""

MAX_ID_LEN = 16


class LexResult:
    """Container for a parsed request."""
    __slots__ = ("cmd", "values", "error")

    def __init__(self, cmd="", values=None, error=None):
        self.cmd = cmd
        self.values = values if values is not None else {}
        self.error = error


def decode_id(text):
    """Return a validated task id or None."""
    if not text or len(text) > MAX_ID_LEN:
        return None
    if not all(ch.isalnum() or ch == "_" for ch in text):
        return None
    return text


def decode_int(text, low, high):
    """Parse a base-10 non-negative integer within inclusive bounds."""
    if not text or not all("0" <= ch <= "9" for ch in text):
        return None
    value = int(text, 10)
    if value < low or value > high:
        return None
    return value


def decode_flag(text):
    """Decode the only two accepted boolean spellings."""
    if text == "0":
        return 0
    if text == "1":
        return 1
    return None


def decode_deps(text):
    """Decode comma-separated dependencies, with '-' for an empty list."""
    if text in ("-", ""):
        return [] if text == "-" else None
    items = text.split(",")
    if len(items) > 8:
        return None
    out = []
    for item in items:
        ident = decode_id(item)
        if ident is None or ident in out:
            return None
        out.append(ident)
    return out


def parse_line(line):
    """Tokenize one non-blank line into a command and key/value map."""
    parts = line.strip().split()
    if not parts:
        return None
    cmd = parts[0].upper()
    values = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return LexResult(error="SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or value == "" or key in values:
            return LexResult(error="SYNTAX")
        values[key] = value
    return LexResult(cmd=cmd, values=values)
