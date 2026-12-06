"""Token, integer, terrain and name validation for the conquest protocol."""

TERRAINS = ["plains", "hills", "forest", "coast", "desert"]
SCORE_BONUS = [100, 300, 250, 150, 50]
ATTACK_BONUS = [1000, 400, 800, 600, 0]
DEFENSE_BONUS = [2000, 4000, 3000, 1000, 0]


def split_tokens(line):
    return line.strip().split()


def parse_int(text):
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isascii() or not body.isdigit():
        return None
    try:
        value = int(text, 10)
    except ValueError:
        return None
    if value < -2147483648 or value > 2147483647:
        return None
    return value


def parse_nonneg(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def valid_name(text):
    if not 1 <= len(text) <= 16:
        return False
    for ch in text:
        if not ch.isascii() or not (ch.isalnum() or ch == "_"):
            return False
    return True


def terrain_id(text):
    if text == "all":
        return 5
    for index, name in enumerate(TERRAINS):
        if text == name:
            return index
    return -1


def terrain_name(index):
    if 0 <= index < len(TERRAINS):
        return TERRAINS[index]
    return "all"


def terrain_score(index):
    return SCORE_BONUS[index] if 0 <= index < 5 else 0


def territory_score(power, loyalty, terrain):
    return power * 3 + loyalty * 2 + terrain_score(terrain)
