"""Deterministic multi-key ranking with explicit insertion ordering."""


def comes_before(left, right, skill):
    """Primary score desc, secondary xp desc, tertiary uid asc."""
    if left.scores[skill] != right.scores[skill]:
        return left.scores[skill] > right.scores[skill]
    if left.xp != right.xp:
        return left.xp > right.xp
    return left.uid < right.uid


def order_users(store, skill):
    """Insertion sort keeps the comparator visible and stable."""
    ordered = list(store.users)
    pos = 1
    while pos < len(ordered):
        item = ordered[pos]
        scan = pos - 1
        while scan >= 0 and comes_before(item, ordered[scan], skill):
            ordered[scan + 1] = ordered[scan]
            scan -= 1
        ordered[scan + 1] = item
        pos += 1
    return ordered


def top_users(store, skill, limit):
    """Trim the ordered table to at most limit entries."""
    ordered = order_users(store, skill)
    if len(ordered) <= limit:
        return ordered
    trimmed = []
    taken = 0
    for user in ordered:
        if taken >= limit:
            break
        trimmed.append(user)
        taken += 1
    return trimmed


def format_rank(rank, user, skill):
    """One protocol line for a ranked member."""
    score = user.scores[skill]
    return "RANK " + str(rank) + " " + user.uid + " " + user.name + " " + str(score) + " " + str(user.xp)
