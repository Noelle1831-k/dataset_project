"""Token and integer parsing shared by every command."""

MAX_DIM = 12
MIN_DIM = 3
MAX_MOVES = 999
MAX_LEVEL = 9
MAX_SEED = 99999
MAX_RANK = 100


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_ints(tokens, count):
    if len(tokens) != count + 1:
        return None
    values = []
    for token in tokens[1:]:
        try:
            value = int(token)
        except ValueError:
            return None
        values.append(value)
    return values


def valid_init(rows, cols, moves, level, seed):
    if rows < MIN_DIM or rows > MAX_DIM:
        return False
    if cols < MIN_DIM or cols > MAX_DIM:
        return False
    if moves < 1 or moves > MAX_MOVES:
        return False
    if level < 1 or level > MAX_LEVEL:
        return False
    if seed < 0 or seed > MAX_SEED:
        return False
    return True


def valid_rank(k):
    return k >= 1 and k <= MAX_RANK


def token_error(tokens, count):
    if len(tokens) != count + 1:
        return "ERR ARGS"
    for token in tokens[1:]:
        try:
            int(token)
        except ValueError:
            return "ERR NOT_INT"
    return None
