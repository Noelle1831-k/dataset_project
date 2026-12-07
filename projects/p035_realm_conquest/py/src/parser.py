TERRAINS = ("plain", "forest", "hill")
TERRAIN_FACTOR = (1, 2, 3)


def parse_int(token):
    """Strictly parse an optionally signed decimal integer."""
    if not token:
        return None
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def parse_terrain(token):
    for index in range(len(TERRAINS)):
        if TERRAINS[index] == token:
            return index
    return -1


def terrain_name(index):
    if 0 <= index < len(TERRAINS):
        return TERRAINS[index]
    return "plain"


def terrain_factor(index):
    if 0 <= index < len(TERRAIN_FACTOR):
        return TERRAIN_FACTOR[index]
    return 1


def parse_owner(token):
    value = parse_int(token)
    if value is None or value < 0 or value > 2:
        return -1
    return value


def valid_name(name):
    return 0 < len(name) <= 20 and all(ch.isalnum() or ch in "_-" for ch in name)
