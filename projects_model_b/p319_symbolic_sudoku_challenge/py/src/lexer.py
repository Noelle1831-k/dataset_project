"""Line lexer and command argument decoder for the Sudoku engine."""

COMMANDS = {"INIT", "PLACE", "REMOVE", "HINT", "UNDO", "CHECK", "STATS", "QUIT", "EXIT"}
ARGUMENTS = {
    "INIT": {"DIFFICULTY"},
    "PLACE": {"R", "C", "V"},
    "REMOVE": {"R", "C"},
    "UNDO": {"N"},
    "HINT": set(), "CHECK": set(), "STATS": set(), "QUIT": set(), "EXIT": set(),
}
NUMERIC = {"R", "C", "V", "N"}
DIFFICULTIES = {"EASY", "MEDIUM", "HARD"}


class LexError(Exception):
    """Syntax or argument error carrying a stable protocol code."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code


def tokenize(line):
    """Split a physical input line into uppercase command tokens."""
    return line.strip().upper().split()


def decode_int(raw):
    """Decode a strict base-10 integer without accepting signs or decimals."""
    text = raw.strip()
    if not text or not text.isdigit():
        raise LexError("ERR_ARG", "expected non-negative integer")
    return int(text)


def parse_request(line):
    """Return a normalized request or raise LexError for invalid syntax."""
    parts = tokenize(line)
    if not parts:
        raise LexError("ERR_SYNTAX", "empty line")
    command = parts[0]
    if command not in COMMANDS:
        raise LexError("ERR_UNKNOWN", command)
    allowed = ARGUMENTS[command]
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("ERR_SYNTAX", token)
        key, raw = token.split("=", 1)
        if key not in allowed or key in args or not raw:
            raise LexError("ERR_SYNTAX", token)
        if key in NUMERIC:
            args[key] = decode_int(raw)
        elif key == "DIFFICULTY":
            if raw not in DIFFICULTIES:
                raise LexError("ERR_ARG", raw)
            args[key] = raw
        else:
            args[key] = raw
    for key in allowed:
        if key not in args and key != "N":
            raise LexError("ERR_MISSING", key)
    if command == "UNDO":
        args.setdefault("N", 1)
    return {"command": command, "args": args}
