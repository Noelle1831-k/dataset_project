"""Filtering, compatibility predicates and range scans over the library."""

from parser import EQUIPS, MUSCLES, parse_choice


def equip_bit(equip_name):
    """Bit flag of one equipment vocabulary entry."""
    idx = parse_choice(equip_name, EQUIPS)
    if idx is None:
        return 0
    return 1 << idx


def compatible(member, exercise):
    """Bodyweight work always fits; other gear must be owned by the member."""
    if exercise["equip"] == "none":
        return True
    return (member["equip"] & equip_bit(exercise["equip"])) != 0


def fits_budget(exercise, remaining):
    """True when the exercise duration still fits the remaining minutes."""
    if remaining < 0:
        return False
    return exercise["minutes"] <= remaining


def collect_eligible(store, member, remaining):
    """Every exercise this member could perform, optionally budget bound."""
    pool = []
    for ex_id in store.exercises:
        exercise = store.exercises[ex_id]
        if not compatible(member, exercise):
            continue
        if remaining is not None and not fits_budget(exercise, remaining):
            continue
        pool.append(exercise)
    return pool


def scan_by_muscle(store, muscle_name):
    """Ascending id listing of one muscle group."""
    out = []
    for ex_id in sorted(store.exercises.keys()):
        exercise = store.exercises[ex_id]
        if exercise["muscle"] == muscle_name:
            out.append(exercise)
    return out


def muscle_of(store, ex_id):
    """Muscle group label of a registered exercise, else empty string."""
    exercise = store.exercises.get(ex_id)
    if exercise is None:
        return ""
    return exercise["muscle"]


def distinct_exercises(sessions):
    """Count distinct exercise ids inside a session slice."""
    seen = set()
    for sess in sessions:
        seen.add(sess["exercise"])
    return len(seen)


def muscle_tally(sessions):
    """Histogram of exercise ids grouped by muscle is resolved by caller."""
    tally = {}
    for sess in sessions:
        key = sess["exercise"]
        tally[key] = tally.get(key, 0) + 1
    return tally


def valid_muscles():
    """Vocabulary tuple re-exported for callers that validate queries."""
    return MUSCLES
