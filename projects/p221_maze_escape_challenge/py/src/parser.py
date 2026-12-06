"""Strict token and integer parsing for the maze command protocol."""

COMMANDS = ("INIT", "MOVE", "UNDO", "STATE", "MAP", "RANK", "STATS", "QUIT")
DIRECTIONS = ("N", "S", "E", "W")


def split_line(line):
    return line.strip().split()


def parse_int(token):
    """Accept only an optional sign followed by decimal digits."""
    if not token:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for index in range(start, len(token)):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
    try:
        return int(token)
    except ValueError:
        return None


def parse_command(tokens):
    """Validate arity and return (command, args, error)."""
    if not tokens:
        return None, [], None
    name = tokens[0].upper()
    if name not in COMMANDS:
        return name, tokens[1:], "CMD"
    args = tokens[1:]
    arities = {
        "INIT": 1,
        "MOVE": 1,
        "UNDO": 0,
        "STATE": 0,
        "MAP": 4,
        "RANK": 1,
        "STATS": 0,
        "QUIT": 0,
    }
    if len(args) != arities[name]:
        return name, args, "SYNTAX"
    return name, args, None


def parse_level(token):
    value = parse_int(token)
    if value is None:
        return None
    if value < 1 or value > 5:
        return None
    return value


def parse_direction(token):
    value = token.upper()
    if value in DIRECTIONS:
        return value
    return None


def parse_positive(token, maximum):
    value = parse_int(token)
    if value is None or value < 1 or value > maximum:
        return None
    return value
