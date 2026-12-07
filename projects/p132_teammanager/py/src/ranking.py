"""Deterministic top-K ranking built on a partial selection sort."""

import store


def better(left, right):
    """Rank order: power desc, skill desc, then id ascending."""
    left_power = store.player_power(left)
    right_power = store.player_power(right)
    if left_power != right_power:
        return left_power > right_power
    if left["skill"] != right["skill"]:
        return left["skill"] > right["skill"]
    return left["id"] < right["id"]


def select_top(players, limit):
    """Move the best candidate into each leading slot, one slot at a time."""
    pool = list(players)
    picked = []
    want = limit if limit < len(pool) else len(pool)
    for slot in range(want):
        best = slot
        for idx in range(slot + 1, len(pool)):
            if better(pool[idx], pool[best]):
                best = idx
        if best != slot:
            pool[slot], pool[best] = pool[best], pool[slot]
        picked.append(pool[slot])
    return picked


def view(state, limit):
    rows = select_top(state["players"], limit)
    lines = []
    for pos, player in enumerate(rows):
        lines.append(
            "RANK %d %s %d" % (pos + 1, player["id"], store.player_power(player))
        )
    lines.append("END %d" % len(rows))
    return lines
