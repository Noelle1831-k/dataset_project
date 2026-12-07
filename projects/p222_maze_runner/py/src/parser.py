"""Line tokenizer and scalar argument parsers with strict validation."""

OPEN = 0
WALL = 1
STAR = 2
EXIT = 3

DIRS = {"U": (-1, 0), "D": (1, 0), "L": (0, -1), "R": (0, 1)}
CELL_TYPES = {"open": OPEN, "wall": WALL, "star": STAR, "exit": EXIT}


def split_line(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int(token):
    if token is None or token == "":
        return None
    start = 1 if token[0] in "+-" else 0
    if start >= len(token):
        return None
    pos = start
    while pos < len(token):
        ch = token[pos]
        if ch < "0" or ch > "9":
            return None
        pos += 1
    value = int(token)
    if value < -2000000000 or value > 2000000000:
        return None
    return value


def parse_pair(tokens):
    if len(tokens) != 2:
        return None
    first = parse_int(tokens[0])
    second = parse_int(tokens[1])
    if first is None or second is None:
        return None
    return (first, second)


def parse_dir(token):
    if token in DIRS:
        return DIRS[token]
    return None


def parse_cell_type(token):
    if token in CELL_TYPES:
        return CELL_TYPES[token]
    return None


def has_no_args(tokens):
    return len(tokens) == 0
