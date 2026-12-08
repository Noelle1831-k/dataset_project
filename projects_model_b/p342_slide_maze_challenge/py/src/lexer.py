"""Strict line tokenization and scalar decoding for the maze protocol."""


class InputError(Exception):
    """A protocol error with a stable machine-readable code."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code


def tokenize(raw_line):
    """Return `(command, options)` or `None` for a blank input line."""
    text = raw_line.strip()
    if not text:
        return None
    pieces = text.split()
    command = pieces[0].upper()
    options = {}
    for piece in pieces[1:]:
        if "=" not in piece:
            raise InputError("SYNTAX", piece)
        key, value = piece.split("=", 1)
        if not key or key in options or value == "":
            raise InputError("SYNTAX", piece)
        options[key] = value
    return command, options


def require_keys(options, required, allowed):
    """Validate required and permitted option names."""
    for key in options:
        if key not in allowed:
            raise InputError("SYNTAX", key)
    for key in required:
        if key not in options:
            raise InputError("ARG", key)


def parse_uint(text, low, high, name="value"):
    """Decode a bounded non-negative decimal integer."""
    if not text or any(ch < "0" or ch > "9" for ch in text):
        raise InputError("ARG", name)
    value = int(text)
    if value < low or value > high:
        raise InputError("ARG", name)
    return value


def parse_coord(text):
    """Decode an `x:y` coordinate token."""
    parts = text.split(":")
    if len(parts) != 2:
        raise InputError("ARG", "coord")
    return parse_uint(parts[0], 0, 11, "x"), parse_uint(parts[1], 0, 11, "y")


def parse_coord_list(text):
    """Decode a comma-separated coordinate list, including the empty list."""
    if text == "":
        return []
    result = []
    for atom in text.split(","):
        if not atom:
            raise InputError("ARG", "coord")
        result.append(parse_coord(atom))
    return result
