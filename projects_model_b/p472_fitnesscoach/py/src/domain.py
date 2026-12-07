"""Domain constants, entity builders and compatibility invariants."""
import lexer

MUSCLES = ("CHEST", "BACK", "LEGS", "CORE", "ARMS", "CARDIO")
GOALS = ("STRENGTH", "FATLOSS", "ENDURANCE", "MOBILITY")
EQUIPS = ("NONE", "DB", "BAR", "MACH", "CARDIO")
CLIENT_EQUIPS = EQUIPS + ("ANY",)
FOCUS = {
    "STRENGTH": ("CHEST", "BACK", "LEGS", "ARMS"),
    "FATLOSS": ("CARDIO", "LEGS", "CORE"),
    "ENDURANCE": ("CARDIO", "LEGS", "CORE"),
    "MOBILITY": ("CORE", "BACK", "LEGS"),
}
PRESCRIBE = {"STRENGTH": (4, 8), "FATLOSS": (3, 15),
             "ENDURANCE": (3, 20), "MOBILITY": (2, 12)}
MAX_SESSIONS = 64
PLAN_LIMITS = (1, 4, 1, 5)


def build_exercise(pairs):
    """Validate and build a library exercise record."""
    lexer.require(pairs, ("id", "name", "muscle", "level", "equip", "dur"))
    name = pairs["name"]
    if not 1 <= len(name) <= 20 or not name.isascii() or not name.isalnum():
        raise lexer.CliError("BAD_ARG")
    return {
        "id": lexer.as_id(pairs, "id"),
        "name": name,
        "muscle": lexer.as_enum(pairs, "muscle", MUSCLES),
        "level": lexer.as_int(pairs, "level", 1, 5),
        "equip": lexer.as_enum(pairs, "equip", EQUIPS),
        "dur": lexer.as_int(pairs, "dur", 5, 90),
    }


def build_client(pairs):
    """Validate and build a client profile with empty accumulators."""
    lexer.require(pairs, ("id", "goal", "level", "equip", "minutes"))
    return {
        "id": lexer.as_id(pairs, "id"),
        "goal": lexer.as_enum(pairs, "goal", GOALS),
        "level": lexer.as_int(pairs, "level", 1, 5),
        "equip": lexer.as_enum(pairs, "equip", CLIENT_EQUIPS),
        "minutes": lexer.as_int(pairs, "minutes", 15, 120),
        "sessions": [],
        "count": 0,
        "total": 0,
        "best": 0,
        "muscles": {muscle: 0 for muscle in MUSCLES},
        "plan": None,
    }


def compatible(client, exercise):
    """True when the client's level and equipment permit the exercise."""
    if exercise["level"] > client["level"]:
        return False
    return (exercise["equip"] == "NONE" or client["equip"] == "ANY"
            or exercise["equip"] == client["equip"])


def clone_client(client):
    """Deep-enough copy so journal snapshots never alias live state."""
    copy = dict(client)
    copy["sessions"] = list(client["sessions"])
    copy["muscles"] = dict(client["muscles"])
    return copy
