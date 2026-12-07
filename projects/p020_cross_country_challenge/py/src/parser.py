"""Tokenization and primitive validation for the race protocol."""

MAX_LINE = 4096
ID_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"
TERRAIN_BP = (10000, 7000, 5500, 8000)


def tokenize_line(line):
    if line is None:
        return []
    text = line.strip()
    if len(text) > MAX_LINE:
        return None
    return text.split()


def parse_int(token, minimum, maximum):
    """Parse an optionally signed decimal token, then enforce a range."""
    if token is None or token == "":
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for index in range(start, len(token)):
        if token[index] < "0" or token[index] > "9":
            return None
    try:
        value = int(token)
    except ValueError:
        return None
    if value < minimum or value > maximum:
        return None
    return value


def valid_id(token):
    if token is None or len(token) < 1 or len(token) > 16:
        return False
    count = 0
    for char in token:
        if char not in ID_CHARS:
            return False
        count += 1
    return count > 0


def terrain_code(progress):
    segment = progress // 100
    return segment % 4


def terrain_bp(progress):
    return TERRAIN_BP[terrain_code(progress)]
