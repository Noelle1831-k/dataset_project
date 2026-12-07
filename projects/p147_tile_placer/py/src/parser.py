"""Line tokenizer plus primitive argument parsers used by every command."""

BOARD_SIZE = 7
TILE_VALUES = {"A": 1, "B": 2, "C": 3, "D": 4, "E": 5}
DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Parse an optionally signed decimal integer, returning None on junk."""
    if not text:
        return None
    body = text
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def parse_pid(text):
    """Parse player identifiers of the exact shape P1 .. P999."""
    if len(text) < 2 or text[0] != "P":
        return None
    num = parse_int(text[1:])
    if num is None or num < 1:
        return None
    return num


def parse_range(text, lo, hi):
    """Parse an integer constrained to the inclusive range [lo, hi]."""
    num = parse_int(text)
    if num is None:
        return None
    if num < lo or num > hi:
        return None
    return num


def parse_coord_pair(rtext, ctext):
    """Parse two separate row/column tokens into a board coordinate."""
    r = parse_range(rtext, 0, BOARD_SIZE - 1)
    c = parse_range(ctext, 0, BOARD_SIZE - 1)
    if r is None or c is None:
        return None
    return (r, c)


def parse_cell(text):
    """Parse a compact `row,col` coordinate token."""
    parts = text.split(",")
    if len(parts) != 2:
        return None
    return parse_coord_pair(parts[0], parts[1])


def parse_tile(text):
    """Map a tile letter to (letter, value) or return None when unknown."""
    if text not in TILE_VALUES:
        return None
    value = TILE_VALUES[text]
    return (text, value)
