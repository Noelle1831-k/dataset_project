"""Tokenizing and validation helpers shared by the FitnessCoach commands."""

MUSCLES = ("chest", "back", "legs", "arms", "core", "cardio")
EQUIPS = ("none", "dumbbell", "barbell", "machine", "band")
GOALS = ("strength", "endurance", "weightloss")


def tokenize(line):
    return line.strip().split()


def is_word(text):
    if not text:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def parse_int(text, low, high):
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def equip_index(name):
    for index, equip in enumerate(EQUIPS):
        if equip == name:
            return index
    return -1


def parse_equip_list(text):
    if text == "-":
        return 0
    mask = 0
    parts = text.split(",")
    for part in parts:
        if part == "":
            return None
        slot = equip_index(part)
        if slot < 0:
            return None
        mask |= 1 << slot
    return mask


def muscle_rank(name):
    for index, muscle in enumerate(MUSCLES):
        if muscle == name:
            return index
    return len(MUSCLES)
