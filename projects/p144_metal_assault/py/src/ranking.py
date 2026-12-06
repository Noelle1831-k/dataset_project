"""Deterministic multi-key ordering: score ranking and threat contact sort."""


def _soldier_key(s):
    return (-s["score"], s["id"])


def _contact_key(e):
    return (-e["threat"], e["id"])


def rank_soldiers(world, k):
    """Return at most k soldiers ordered by score desc, then id asc."""
    ordered = sorted(world["soldiers"], key=_soldier_key)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    if limit < 1:
        return []
    return ordered[:limit]


def sort_contacts(enemies):
    """Living contacts ordered by threat desc, then id asc."""
    ordered = sorted(enemies, key=_contact_key)
    return ordered


def rank_report(world, k):
    rows = rank_soldiers(world, k)
    lines = ["RANK n=%d" % len(rows)]
    pos = 1
    for s in rows:
        lines.append("POS %d id=%d score=%d kills=%d" % (pos, s["id"], s["score"], s["kills"]))
        pos += 1
    return "\n".join(lines)
