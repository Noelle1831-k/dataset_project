"""Line tokenizer and typed argument decoders for the blend engine."""

COMMANDS = {
    "LOAD": ("id", "bpm", "gain", "beats"),
    "UPDATE": ("id", "bpm", "gain"),
    "REMOVE": ("id",),
    "BLEND": ("out", "a", "b", "fade", "shift"),
    "ROLLBACK": ("steps",),
    "INSPECT": ("id",),
    "LEADERBOARD": ("metric", "n"),
}


def parse_line(line):
    """Return (command, args, error); command STOP means a clean exit."""
    tokens = line.split()
    if not tokens:
        return None, {}, None
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) == 1:
            return "STOP", {}, None
        return None, {}, "SYNTAX"
    allowed = COMMANDS.get(command)
    if allowed is None:
        return None, {}, "SYNTAX"
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return None, {}, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            return None, {}, "SYNTAX"
        args[key] = value
    if tuple(args.keys()) != allowed:
        if set(args) != set(allowed):
            return None, {}, "SYNTAX"
    return command, args, None


def valid_id(value):
    """Check the portable identifier alphabet and length."""
    if value is None or not 1 <= len(value) <= 16:
        return False
    return all(c.isascii() and (c.isalnum() or c in "_-") for c in value)


def parse_int(value):
    """Decode a base-10 signed integer without platform-specific syntax."""
    if value is None or value == "":
        return None
    body = value[1:] if value[0] in "+-" else value
    if not body or any(c < "0" or c > "9" for c in body):
        return None
    try:
        number = int(value, 10)
    except ValueError:
        return None
    return number


def int_arg(args, key, low, high):
    """Return a bounded integer argument, or None when it is invalid."""
    parsed = parse_int(args.get(key))
    if parsed is None or parsed < low or parsed > high:
        return None
    return parsed
