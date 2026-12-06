"""Deterministic multi-key ranking with id ascending as the tie-breaker."""

from store import Structure


def score(structure, turn):
    """Integer desirability score: income and cost weighted, age penalised."""
    base = structure.income * 100
    base += structure.total_cost() * 10
    age = turn - structure.build_turn
    return base - age


def compare(left, right):
    """Order by score descending, then by id ascending."""
    if left[0] != right[0]:
        return -1 if left[0] > right[0] else 1
    if left[1] < right[1]:
        return -1
    if left[1] > right[1]:
        return 1
    return 0


def rank(state, limit):
    """Top-k structures as (score, id, structure) tuples in canonical order."""
    rows = []
    for sid in state.ordered_ids():
        structure = state.get(sid)
        rows.append((score(structure, state.turn), sid, structure))
    rows.sort(key=lambda row: (-row[0], row[1]))
    if limit > len(rows):
        limit = len(rows)
    return rows[:limit]


def render(state, limit):
    """Render the ranking table, or TOP_EMPTY when nothing stands."""
    rows = rank(state, limit)
    if not rows:
        return "TOP_EMPTY"
    lines = []
    for position in range(len(rows)):
        points, sid, structure = rows[position]
        lines.append("TOP {} {} {} {}".format(position + 1, sid, structure.kind, points))
    return "\n".join(lines)


def top_income(state):
    """Highest single-structure income, used by aggregate reports."""
    best = 0
    for sid in state.ordered_ids():
        structure = state.get(sid)
        if best < structure.income:
            best = structure.income
    return best
