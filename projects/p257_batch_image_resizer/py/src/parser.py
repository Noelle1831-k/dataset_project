import re

INT_PATTERN = re.compile(r"^[+-]?[0-9]+$")
MAX_ABS_INT = 2000000000
ARITY = {
    "ADD": 6,
    "SET": 3,
    "RESIZE": 1,
    "DEL": 1,
    "UNDO": 0,
    "RANK": 1,
    "STATS": 0,
}
FORMATS = ("JPEG", "PNG", "GIF")
MODES = ("FIT", "FILL", "STRETCH")
ALGOS = ("NEAREST", "BILINEAR", "LANCZOS")


class CliError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_integer(token):
    if not INT_PATTERN.match(token):
        raise CliError("BAD_INT")
    value = int(token)
    if abs(value) > MAX_ABS_INT:
        raise CliError("BAD_INT")
    return value


def parse_id(token):
    value = parse_integer(token)
    if value < 1 or value > 999999:
        raise CliError("BAD_ID")
    return value


def parse_dimension(token):
    value = parse_integer(token)
    if value < 1 or value > 10000:
        raise CliError("BAD_DIMENSION")
    return value


def parse_format(token):
    value = token.upper()
    if value not in FORMATS:
        raise CliError("BAD_FORMAT")
    return value


def parse_mode(token):
    value = token.upper()
    if value not in MODES:
        raise CliError("BAD_MODE")
    return value


def parse_algo(token):
    value = token.upper()
    if value not in ALGOS:
        raise CliError("BAD_ALGO")
    return value


def parse_command(line):
    tokens = line.split()
    if not tokens:
        return None
    command = tokens[0].upper()
    if command not in ARITY and command not in ("LIST", "QUIT"):
        raise CliError("UNKNOWN_COMMAND")
    if command in ARITY:
        if len(tokens) - 1 != ARITY[command]:
            raise CliError("ARG_COUNT")
    elif command == "LIST" and len(tokens) > 2:
        raise CliError("ARG_COUNT")
    elif command == "QUIT" and len(tokens) != 1:
        raise CliError("ARG_COUNT")
    return command, tokens[1:]
