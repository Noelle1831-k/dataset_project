"""Predicate filtering, multi-key ordering and top-K ranking."""
from domain import gap_of


SORT_KEYS = ("progress", "gap", "due", "id")


def passes_filters(goal, status, min_bp):
    """Applies the optional status equality and basis-point floor."""
    if status is not None and goal.status() != status:
        return False
    if min_bp is not None and goal.progress_bp() < min_bp:
        return False
    return True


def filter_goals(goal_list, status, min_bp):
    """Returns the subset of goals satisfying both optional predicates."""
    selected = []
    for goal in goal_list:
        if passes_filters(goal, status, min_bp):
            selected.append(goal)
    return selected


def sort_key(sort_name):
    """Builds the total order for one leaderboard mode (id always last)."""
    if sort_name == "progress":
        return lambda goal: (-goal.progress_bp(), goal.goal_id)
    if sort_name == "gap":
        return lambda goal: (gap_of(goal.funded_cents, goal.target_cents),
                             goal.goal_id)
    if sort_name == "due":
        return lambda goal: (goal.due_day, goal.goal_id)
    return lambda goal: (goal.goal_id,)


def build_leaderboard(goal_list, sort_name, top, status, min_bp):
    """Returns (visible rows, number of goals that passed the filters)."""
    selected = filter_goals(goal_list, status, min_bp)
    ordered = sorted(selected, key=sort_key(sort_name))
    visible = ordered[:top]
    return visible, len(selected)


def format_leaderboard(sort_name, top, count, rows):
    """Renders the header plus one RANK row per visible goal."""
    lines = ["LEADERBOARD sort=%s top=%d count=%d" % (sort_name, top, count)]
    rank = 0
    for goal in rows:
        rank += 1
        lines.append("RANK %d id=%s progress_bp=%d gap=%d due=%d" % (
            rank, goal.goal_id, goal.progress_bp(),
            gap_of(goal.funded_cents, goal.target_cents), goal.due_day))
    return lines


def best_by(goal_list, sort_name):
    """Single-winner helper shared by diagnostics and report ordering."""
    ordered = sorted(goal_list, key=sort_key(sort_name))
    if not ordered:
        return None
    return ordered[0]
