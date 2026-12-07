"""Predicate filters, multi-key ordering, and bounded top-K selection."""


def filter_quests(rows, role_map, status=None, role=None, min_difficulty=None):
    """Filter quest rows by status, team role, and minimum difficulty."""
    selected = []
    for row in rows:
        if status is not None and row["status"] != status:
            continue
        if min_difficulty is not None and row["difficulty"] < min_difficulty:
            continue
        if role is not None:
            matched = False
            for member_id in row["team"]:
                if role_map.get(member_id) == role:
                    matched = True
                    break
            if not matched:
                continue
        selected.append(row)
    return selected


def filter_members(rows, role=None, min_points=None):
    """Filter member rows by role and score floor."""
    selected = []
    for row in rows:
        if role is not None and row["role"] != role:
            continue
        if min_points is not None and row["points"] < min_points:
            continue
        selected.append(row)
    return selected


def sort_quests(rows, mode):
    """Sort quests by an explicit descending metric with an id tie-break."""
    if mode == "reward":
        return sorted(rows, key=lambda row: (-row["reward"], row["id"]))
    if mode == "progress":
        return sorted(rows, key=lambda row: (-row["pct"], row["id"]))
    if mode == "difficulty":
        return sorted(rows, key=lambda row: (-row["difficulty"], row["id"]))
    if mode == "status":
        return sorted(rows, key=lambda row: (row["rank"], row["id"]))
    return sorted(rows, key=lambda row: row["id"])


def sort_members(rows, mode):
    """Sort members by a descending score metric or canonical identifier."""
    if mode == "points":
        return sorted(rows, key=lambda row: (-row["points"], row["id"]))
    if mode == "completed":
        return sorted(rows, key=lambda row: (-row["completed"], row["id"]))
    if mode == "active":
        return sorted(rows, key=lambda row: (-row["active"], row["id"]))
    return sorted(rows, key=lambda row: row["id"])


def bounded(rows, limit):
    """Apply an optional result limit after ordering."""
    if limit is None or limit >= len(rows):
        return rows
    return rows[:limit]
