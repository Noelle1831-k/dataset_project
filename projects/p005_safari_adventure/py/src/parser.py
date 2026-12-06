TERRAINS = ["savanna", "delta", "highland"]
TERRAIN_FACTOR = {"savanna": 1, "delta": 2, "highland": 3}


def parse_int(token):
    if not token:
        return None
    body = token
    if token[0] == "+" or token[0] == "-":
        body = token[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value > 1000000000:
        return 1000000001
    if value < -1000000000:
        return -1000000001
    return value


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def valid_terrain(token):
    return token in TERRAINS


def valid_word(token, max_len, dash):
    if not token or len(token) > max_len:
        return False
    for ch in token:
        alnum = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")
        if not (alnum or ch == "_" or (dash and ch == "-")):
            return False
    return True


def tokenize(line):
    return line.strip().split()


def require_arity(tokens, count):
    return len(tokens) == count
