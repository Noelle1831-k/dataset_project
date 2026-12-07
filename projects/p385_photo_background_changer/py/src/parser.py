import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,15}$")
COLOR_RE = re.compile(r"^[A-Za-z0-9]{1,8}$")
INT_RE = re.compile(r"^[+-]?[0-9]+$")

MIN_DIM = 1
MAX_DIM = 64
MAX_REFINE = 16
MAX_RANK = 1000


def split_line(line):
    return line.strip().split()


def parse_int(token):
    if not INT_RE.match(token):
        return None
    value = int(token)
    if value < -100000 or value > 100000:
        return None
    return value


def parse_int_in(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_id(token):
    if not ID_RE.match(token):
        return None
    return token


def parse_color(token):
    if not COLOR_RE.match(token):
        return None
    return token.lower()


def parse_canvas_header(args):
    """NEW: id w h bg -> tuple or error code string."""
    if len(args) != 4:
        return "ARGS"
    cid = parse_id(args[0])
    if cid is None:
        return "SYNTAX"
    color = parse_color(args[3])
    if color is None:
        return "SYNTAX"
    w = parse_int_in(args[1], MIN_DIM, MAX_DIM)
    h = parse_int_in(args[2], MIN_DIM, MAX_DIM)
    if w is None or h is None:
        return "RANGE"
    return (cid, w, h, color)


def parse_rect(args):
    """SUBJECT: id x y rw rh -> tuple or error code string."""
    if len(args) != 5:
        return "ARGS"
    cid = parse_id(args[0])
    if cid is None:
        return "SYNTAX"
    x = parse_int(args[1])
    y = parse_int(args[2])
    rw = parse_int(args[3])
    rh = parse_int(args[4])
    if x is None or y is None or rw is None or rh is None:
        return "SYNTAX"
    if x < 0 or y < 0 or rw < 1 or rh < 1:
        return "RANGE"
    return (cid, x, y, rw, rh)


def parse_refine(args):
    """REFINE: id mode n -> tuple or error code string."""
    if len(args) != 3:
        return "ARGS"
    cid = parse_id(args[0])
    if cid is None:
        return "SYNTAX"
    mode = args[1].lower()
    if mode != "grow" and mode != "shrink":
        return "SYNTAX"
    steps = parse_int_in(args[2], 0, MAX_REFINE)
    if steps is None:
        return "RANGE"
    return (cid, mode, steps)


def parse_rank(args):
    """RANK: k [min_bp] -> tuple or error code string."""
    if len(args) < 1 or len(args) > 2:
        return "ARGS"
    k = parse_int_in(args[0], 1, MAX_RANK)
    if k is None:
        return "RANGE"
    floor = 0
    if len(args) == 2:
        floor = parse_int_in(args[1], 0, 10000)
        if floor is None:
            return "RANGE"
    return (k, floor)
