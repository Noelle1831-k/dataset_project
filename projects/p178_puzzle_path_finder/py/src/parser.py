"""Token and argument parsing helpers for the puzzle CLI."""

MIN_DIM = 1
MAX_DIM = 40
LIMIT = 2147483647
DIRECTIONS = "UDLR"


def split_tokens(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(token):
    """Parse a strict signed decimal integer, returning None on failure."""
    if token is None or len(token) == 0:
        return None
    sign = 1
    start = 0
    first = token[0]
    if first == "-" or first == "+":
        sign = -1 if first == "-" else 1
        start = 1
    if start == len(token):
        return None
    for index in range(start, len(token)):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
    value = sign * int(token[start:])
    if value < -LIMIT or value > LIMIT:
        return None
    return value


def parse_dir(token):
    """Accept exactly one uppercase arrow direction."""
    if token is not None and len(token) == 1 and token in DIRECTIONS:
        return token
    return None


def exact_args(args, needed):
    """Check the arity of a command argument list."""
    return len(args) == needed


def parse_coord_pair(args, offset):
    """Parse one coordinate pair, preserving None when either field is bad."""
    if offset + 1 >= len(args):
        return None
    x = parse_int(args[offset])
    y = parse_int(args[offset + 1])
    if x is None or y is None:
        return None
    return x, y


def in_bounds(width, height, x, y):
    """Return whether one-based coordinates are inside the board."""
    if x is None or y is None:
        return False
    return x >= MIN_DIM and x <= width and y >= MIN_DIM and y <= height


def rotate_dir(direction):
    """Rotate an arrow direction one quarter turn clockwise."""
    mapping = {"U": "R", "R": "D", "D": "L", "L": "U"}
    return mapping[direction]
