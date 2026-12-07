"""Line tokenizer and strict scalar decoders for the shape CLI."""

COMMANDS = {
    "REGISTER", "TRANSFORM", "REMOVE", "ROLLBACK",
    "INSPECT", "FILTER", "REPORT", "EXIT", "QUIT",
}


def parse_int(raw, low, high):
    """Decode a base-10 integer within inclusive bounds, or return None."""
    if raw is None or raw == "":
        return None
    body = raw[1:] if raw[0] == "-" else raw
    if body == "" or not body.isdigit() or len(body) > 18:
        return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def parse_line(line):
    """Return (command, args, error); a blank line yields (None, None, None)."""
    stripped = line.strip()
    if stripped == "":
        return None, None, None
    pieces = stripped.split()
    head = pieces[0].upper()
    if head not in COMMANDS:
        return None, None, "CMD"
    args = {}
    for piece in pieces[1:]:
        if piece.count("=") != 1:
            return None, None, "SYNTAX"
        key, value = piece.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key in args:
            return None, None, "SYNTAX"
        args[key] = value
    return head, args, None


def require_keys(args, allowed, required):
    """Validate key coverage and mandatory fields without type conversion."""
    for key in args:
        if key not in allowed:
            return "ARG"
    for key in required:
        if key not in args:
            return "ARG"
    return None
