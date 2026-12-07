"""Line tokenizer and strict argument validation for Stat Tracker."""

MAX_ID = 1000000
MAX_METRIC = 1000000
MAX_NAME = 32
METRICS = ("goals", "assists", "saves", "points")
COMMANDS = ("INIT", "ADD", "UPDATE", "DEL", "UNDO", "QUERY", "RANK", "STATS", "QUIT")


class InputError(Exception):
    """A recoverable command error carrying its protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_int(token, low, high):
    """Parse a plain decimal integer and enforce an inclusive range."""
    if token is None or token == "":
        raise InputError("ERR ARG")
    if token[0] == "+":
        token = token[1:]
    if token == "" or token[0] == "-" and len(token) == 1:
        raise InputError("ERR ARG")
    start = 1 if token[0] == "-" else 0
    for index in range(start, len(token)):
        if not token[index].isdigit():
            raise InputError("ERR ARG")
    value = int(token)
    if value < low or value > high:
        raise InputError("ERR ARG")
    return value


def valid_name(token):
    """Names are compact printable tokens without whitespace."""
    if token is None or len(token) == 0 or len(token) > MAX_NAME:
        return False
    for char in token:
        if char.isspace() or ord(char) < 33 or ord(char) > 126:
            return False
    return True


def parse_metric(token):
    """Normalize a supported scoring metric or raise the metric error."""
    if token is None or token.lower() not in METRICS:
        raise InputError("ERR METRIC")
    return token.lower()


def parse_line(line):
    """Split one input line into an uppercase command and argument tokens."""
    stripped = line.strip()
    if stripped == "":
        return None
    parts = stripped.split()
    command = parts[0].upper()
    if command not in COMMANDS:
        raise InputError("ERR SYNTAX")
    return command, parts[1:]
