"""Line tokenizer and strict integer decoder for the colour-swap protocol."""

KNOWN_COMMANDS = ("INIT", "SWAP", "UNDO", "FILTER", "BOARD", "STATS", "QUIT", "EXIT")
MAX_LINE_TOKENS = 300
INT_LIMIT = 1_000_000


def tokenize_line(line):
    """Split one protocol line into whitespace-delimited tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def decode_int(token):
    """Decode a signed base-10 integer, returning None for malformed input."""
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isdigit():
        return None
    try:
        value = int(token)
    except ValueError:
        return None
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def parse_line(line):
    """Parse a command line into a command, integer arguments, and syntax state."""
    tokens = tokenize_line(line)
    if not tokens:
        return {"blank": True, "command": "", "args": [], "error": None}
    if len(tokens) > MAX_LINE_TOKENS:
        return {"blank": False, "command": tokens[0].upper(), "args": [], "error": "SYNTAX"}
    command = tokens[0].upper()
    if command not in KNOWN_COMMANDS:
        return {"blank": False, "command": command, "args": [], "error": "UNKNOWN_CMD"}
    args = []
    for token in tokens[1:]:
        value = decode_int(token)
        if value is None:
            return {"blank": False, "command": command, "args": [], "error": "SYNTAX"}
        args.append(value)
    return {"blank": False, "command": command, "args": args, "error": None}


def command_arity(command):
    """Return the fixed argument count, or -1 for INIT's variable payload."""
    if command in ("UNDO", "BOARD", "STATS", "QUIT", "EXIT"):
        return 0
    if command == "SWAP":
        return 4
    if command == "FILTER":
        return 1
    if command == "INIT":
        return -1
    return 0
