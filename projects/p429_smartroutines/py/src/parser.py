import re

ID_RE = re.compile(r"[A-Za-z0-9_-]{1,32}")
CATEGORIES = {"strength", "cardio", "mobility"}
GOALS = {"strength", "cardio", "weight", "flex"}
EQUIPMENT = {"none", "home", "gym"}


def split_line(line):
    return line.strip().split()


def parse_int(text):
    if not re.fullmatch(r"-?[0-9]+", text):
        return None
    return int(text)


def valid_id(text):
    return bool(ID_RE.fullmatch(text))


def parse_exercise(args):
    if len(args) != 7:
        return None, "SYNTAX"
    eid, name, category, minutes, intensity, equipment, calories = args
    if not valid_id(eid) or not ID_RE.fullmatch(name):
        return None, "BAD_ID"
    if category not in CATEGORIES:
        return None, "BAD_CATEGORY"
    if equipment not in EQUIPMENT:
        return None, "BAD_EQUIPMENT"
    minutes, intensity, calories = parse_int(minutes), parse_int(intensity), parse_int(calories)
    if minutes is None or intensity is None or calories is None:
        return None, "BAD_RANGE"
    if not (1 <= minutes <= 240 and 1 <= intensity <= 5 and 0 <= calories <= 5000):
        return None, "BAD_RANGE"
    return {"id": eid, "name": name, "category": category, "minutes": minutes,
            "intensity": intensity, "equipment": equipment, "calories": calories}, None


def parse_profile(args):
    if len(args) != 5:
        return None, "SYNTAX"
    uid, level, goal, max_minutes, equipment = args
    if not valid_id(uid):
        return None, "BAD_ID"
    if goal not in GOALS:
        return None, "BAD_CATEGORY"
    if equipment not in EQUIPMENT:
        return None, "BAD_EQUIPMENT"
    level, max_minutes = parse_int(level), parse_int(max_minutes)
    if level is None or max_minutes is None:
        return None, "BAD_RANGE"
    if not (1 <= level <= 5 and 5 <= max_minutes <= 600):
        return None, "BAD_RANGE"
    return {"id": uid, "level": level, "goal": goal, "max_minutes": max_minutes,
            "equipment": equipment}, None


def equipment_tier(name):
    return {"none": 0, "home": 1, "gym": 2}.get(name, -1)


def goal_bonus(goal, category):
    table = {
        "strength": {"strength": 120, "cardio": 20, "mobility": 30},
        "cardio": {"strength": 40, "cardio": 120, "mobility": 20},
        "weight": {"strength": 75, "cardio": 75, "mobility": 20},
        "flex": {"strength": 20, "cardio": 30, "mobility": 120},
    }
    return table[goal].get(category, 0)
