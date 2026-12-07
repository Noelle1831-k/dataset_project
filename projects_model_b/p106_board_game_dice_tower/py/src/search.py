"""Predicate filtering, multi-key ordering, and top-K selection."""


def contains_face(roll, face):
    """Return whether any die in a roll shows the requested face."""
    for value in roll.values:
        if value == face:
            return True
    return False


def accepts(roll, player, minimum, maximum, face):
    """Evaluate the complete filter conjunction with early guards."""
    if player is not None and roll.player != player:
        return False
    if roll.total < minimum or roll.total > maximum:
        return False
    if face is not None and not contains_face(roll, face):
        return False
    return True


def filter_rolls(rolls, player, minimum, maximum, face):
    """Return accepted rolls in ascending roll-id order."""
    chosen = [roll for roll in rolls if accepts(roll, player, minimum, maximum, face)]
    chosen.sort(key=lambda roll: roll.roll_id)
    return chosen


def rank_key(roll):
    """Descending total, descending best, then ascending id."""
    return -roll.total, -roll.best, roll.roll_id


def rank_rolls(rolls, top):
    """Return at most top rolls under the canonical ranking."""
    ranked = sorted(rolls, key=rank_key)
    return ranked[:top]


def lookup_player(rolls, player):
    """Collect rolls belonging to one player for query helpers."""
    matches = []
    for roll in rolls:
        if roll.player == player:
            matches.append(roll)
    return matches
