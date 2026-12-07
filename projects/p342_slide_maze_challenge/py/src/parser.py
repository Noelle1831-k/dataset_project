"""Token and primitive argument parsing for the maze engine."""

ALPHABET = "._#PE*T"


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, low, high):
    if not token or len(token) > 9:
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if not token or len(token) > 32:
        return False
    for ch in token:
        if not (("A" <= ch <= "Z") or ("a" <= ch <= "z")
                or ("0" <= ch <= "9") or ch == "_" or ch == "-"):
            return False
    return True


def parse_dir(token):
    if len(token) != 1:
        return None
    return token if token in "UDLR" else None


def parse_init(tokens):
    if len(tokens) < 2:
        return None
    ident = tokens[1]
    if not valid_id(ident):
        return None
    if len(tokens) < 4:
        return None
    rows = parse_int(tokens[2], 1, 50)
    cols = parse_int(tokens[3], 1, 50)
    if rows is None or cols is None or rows * cols > 2500:
        return None
    if len(tokens) != 4 + rows:
        return None
    cells = tokens[4:]
    for row in cells:
        if len(row) != cols:
            return None
        for ch in row:
            if ch not in ALPHABET:
                return None
    return (ident, rows, cols, cells)
