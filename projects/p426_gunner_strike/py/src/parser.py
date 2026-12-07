"""Line tokenizer plus strict integer, identifier and weapon parsing."""

WEAPONS = {
    "pistol": (1, 18),
    "smg": (3, 34),
    "cannon": (6, 70),
}

ABILITIES = ("power", "armor", "ammo")

RANK_KEYS = {"power": "power", "armor": "armor", "ammo": "ammo_up"}

COST_TABLE = {
    "power": (150, 250, 350),
    "armor": (120, 220, 320),
    "ammo": (100, 180, 260),
}

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def tokenize(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()


def parse_int(text):
    if text is None or text == "":
        return None
    if text[0] == "+" or text[0] == "-":
        body = text[1:]
    else:
        body = text
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            return None
    if text[0] == "-":
        value = -value
    return value


def parse_id(text):
    if text is None:
        return None
    if len(text) < 1 or len(text) > 12:
        return None
    for ch in text:
        if ch not in ID_CHARS:
            return None
    return text


def weapon_spec(name):
    if name not in WEAPONS:
        return None
    return WEAPONS[name]


def ability_key(name):
    if name not in RANK_KEYS:
        return None
    return RANK_KEYS[name]


def upgrade_cost(name, rank):
    return COST_TABLE[name][rank]
