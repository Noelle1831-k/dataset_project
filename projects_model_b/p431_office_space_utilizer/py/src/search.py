"""Predicate filtering, deterministic sorting, and top-K ranking."""
from domain import BASIS_POINTS
from lexer import parse_int


def matches(workspace, criteria):
    """Evaluate all supplied range and zone predicates."""
    if "zone" in criteria and workspace.zone != criteria["zone"]:
        return False
    if "min_util" in criteria and workspace.utilization_bps() < criteria["min_util"]:
        return False
    if "max_util" in criteria and workspace.utilization_bps() > criteria["max_util"]:
        return False
    if "min_seats" in criteria and workspace.seats < criteria["min_seats"]:
        return False
    if "max_seats" in criteria and workspace.seats > criteria["max_seats"]:
        return False
    return True


def filter_workspaces(records, criteria):
    """Return matching records ordered by identifier."""
    selected = [workspace for workspace in records if matches(workspace, criteria)]
    selected.sort(key=lambda workspace: workspace.wid)
    return selected


def ranking_key(workspace):
    """Rank by utilization, then occupancy, then id ascending."""
    return (-workspace.utilization_bps(), -workspace.occupied, workspace.wid)


def leaderboard(records, limit):
    """Select up to limit records under the canonical ranking key."""
    ordered = sorted(records, key=ranking_key)
    return ordered[:limit]


def validate_criteria(fields):
    """Normalize numeric filter bounds and reject inverted ranges."""
    criteria = {}
    for key, value in fields.items():
        if key == "zone":
            criteria[key] = value
            continue
        if key not in ("min_util", "max_util", "min_seats", "max_seats"):
            raise ValueError("BAD_FIELD")
        if key.endswith("util"):
            number = parse_int(value, 0, BASIS_POINTS)
        else:
            number = parse_int(value, 1, 1000)
        criteria[key] = number
    if "min_util" in criteria and "max_util" in criteria:
        if criteria["min_util"] > criteria["max_util"]:
            raise ValueError("BAD_INT")
    if "min_seats" in criteria and "max_seats" in criteria:
        if criteria["min_seats"] > criteria["max_seats"]:
            raise ValueError("BAD_INT")
    return criteria
