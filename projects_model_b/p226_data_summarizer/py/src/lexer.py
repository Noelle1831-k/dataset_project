"""Line lexer and strict scalar decoders for the Data Summarizer."""

COMMANDS = frozenset(("ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "SUMMARY", "LEADERBOARD"))
MUTATING = frozenset(("ADD", "UPDATE", "REMOVE"))


class LineError(Exception):
    """A protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_command(raw):
    """Split one input line into a normalized command and raw arguments."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    word = parts[0].upper()
    args = parts[1:]
    if word in ("EXIT", "QUIT"):
        return {"cmd": "EXIT", "args": args}
    if word not in COMMANDS:
        raise LineError("UNKNOWN_COMMAND")
    if len(args) > 8:
        raise LineError("SYNTAX")
    return {"cmd": word, "args": args}


def parse_int(text, low, high, code):
    """Parse an unsigned decimal integer within inclusive bounds."""
    if not text or len(text) > 12 or any(ch < "0" or ch > "9" for ch in text):
        raise LineError(code)
    number = int(text)
    if number < low or number > high:
        raise LineError(code)
    return number


def parse_options(args, allowed):
    """Parse unique key=value options and reject malformed or unknown keys."""
    options = {}
    for arg in args:
        if arg.count("=") != 1:
            raise LineError("SYNTAX")
        key, value = arg.split("=", 1)
        if key not in allowed or key in options or not value:
            raise LineError("BAD_ARG")
        options[key] = value
    return options
