TERRAINS = ["PLAIN", "HILL", "FOREST", "MOUNTAIN", "FORT"]
TERRAIN_MUL = {"PLAIN": 100, "HILL": 130, "FOREST": 115, "MOUNTAIN": 160, "FORT": 200}
TERRAIN_COST = {"PLAIN": 1, "HILL": 3, "FOREST": 2, "MOUNTAIN": 5, "FORT": 2}
UNIT_MUL = {"INFANTRY": 100, "CAVALRY": 125, "ARCHER": 110}


def tokenize(line):
    return line.split()


def parse_int(tok):
    if tok is None:
        return (False, 0)
    s = tok
    if len(s) == 0:
        return (False, 0)
    neg = False
    i = 0
    if s[0] == "-":
        neg = True
        i = 1
    elif s[0] == "+":
        i = 1
    if i >= len(s):
        return (False, 0)
    total = 0
    while i < len(s):
        ch = s[i]
        if ch < "0" or ch > "9":
            return (False, 0)
        total = total * 10 + (ord(ch) - 48)
        i += 1
    if neg:
        total = -total
    return (True, total)


def parse_nonneg(tok):
    ok, val = parse_int(tok)
    if not ok:
        return (False, 0)
    if val < 0:
        return (False, 0)
    return (True, val)


def terrain_mul(name):
    return TERRAIN_MUL.get(name, -1)


def terrain_cost(name):
    return TERRAIN_COST.get(name, -1)


def unit_mul(name):
    return UNIT_MUL.get(name, -1)


def is_terrain(name):
    return name in TERRAIN_MUL


def is_unit(name):
    return name in UNIT_MUL
