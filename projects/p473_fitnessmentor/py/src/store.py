"""In-memory entity containers and lookup helpers."""

MAX_EXERCISES = 256
MAX_MEMBERS = 128
MAX_SESSIONS = 4096
MAX_UNDO = 256
PLAN_LIMIT = 8


class Store:
    """Single mutable state bundle shared by every command handler."""

    def __init__(self):
        self.exercises = {}
        self.members = {}
        self.sessions = []
        self.undo = []
        self.sequence = 0

    def next_sequence(self):
        self.sequence += 1
        return self.sequence


def make_exercise(store, ex_id, name, muscle, equip, minutes, intensity):
    """Build a normalized exercise record."""
    return {
        "id": ex_id,
        "name": name,
        "muscle": muscle,
        "equip": equip,
        "minutes": minutes,
        "intensity": intensity,
        "seq": store.next_sequence(),
    }


def make_member(store, member_id, name, goal, level, equip_mask):
    """Build a normalized member profile without an availability budget."""
    return {
        "id": member_id,
        "name": name,
        "goal": goal,
        "level": level,
        "equip": equip_mask,
        "budget": 0,
        "has_budget": False,
        "seq": store.next_sequence(),
    }


def find_exercise(store, ex_id):
    """Return the exercise record or None."""
    return store.exercises.get(ex_id)


def find_member(store, member_id):
    """Return the member record or None."""
    return store.members.get(member_id)


def is_full(exercises, members):
    """Capacity guard used before creating entities."""
    if exercises:
        return len(exercises) >= MAX_EXERCISES
    return len(members) >= MAX_MEMBERS


def exercise_count(store):
    """Number of registered exercises."""
    return len(store.exercises)


def member_count(store):
    """Number of registered members."""
    return len(store.members)


def sessions_for(store, member_id):
    """All logged sessions of one member in append order."""
    out = []
    for sess in store.sessions:
        if sess["member"] == member_id:
            out.append(sess)
    return out


def count_references(store, ex_id):
    """How many logged sessions reference this exercise."""
    total = 0
    for sess in store.sessions:
        if sess["exercise"] == ex_id:
            total += 1
    return total
