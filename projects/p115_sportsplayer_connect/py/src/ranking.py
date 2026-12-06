"""Deterministic multi-key ordering, scoring and incremental top-K selection."""

SKILL_SPAN = 10
SCORE_OVERLAP_WEIGHT = 2
SCORE_PROXIMITY_WEIGHT = 100


def score_of(overlap, gap):
    proximity = SKILL_SPAN - gap
    if proximity < 0:
        proximity = 0
    return overlap * SCORE_OVERLAP_WEIGHT + proximity * SCORE_PROXIMITY_WEIGHT


def rank_key(row):
    return (-row["score"], -row["overlap"], row["gap"], row["pid"])


def sort_rows(rows):
    return sorted(rows, key=rank_key)


def insert_ranked(ordered, row, limit):
    """Insert one row into an already ordered bounded list."""
    pos = 0
    key = rank_key(row)
    while pos < len(ordered):
        if key < rank_key(ordered[pos]):
            break
        pos += 1
    if pos >= limit:
        return ordered
    ordered.insert(pos, row)
    if len(ordered) > limit:
        ordered.pop()
    return ordered


def take_top(rows, limit):
    if limit <= 0:
        return []
    if len(rows) <= limit:
        return sort_rows(rows)
    ordered = []
    for row in rows:
        insert_ranked(ordered, row, limit)
    return ordered
