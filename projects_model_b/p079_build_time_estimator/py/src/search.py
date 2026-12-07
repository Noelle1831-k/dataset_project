"""Predicate scanning, ordered filtering, and top-K leaderboards."""
import domain


def _total_and_status(project):
    total = domain.estimate(project)[3]
    return total, domain.status_for(total)


def matches(project, filters):
    """Apply status, total-range, and team-range predicates conjunctively."""
    total, status = _total_and_status(project)
    if "status" in filters and status != filters["status"].upper():
        return False
    if "min_total" in filters and total < filters["min_total"]:
        return False
    if "max_total" in filters and total > filters["max_total"]:
        return False
    if "min_team" in filters and project.team < filters["min_team"]:
        return False
    if "max_team" in filters and project.team > filters["max_team"]:
        return False
    return True


def filter_projects(projects, filters):
    """Return canonical ITEM lines sorted by ascending identifier."""
    selected = [project for project in projects if matches(project, filters)]
    selected.sort(key=lambda project: project.ident)
    lines = [f"OK FILTER count={len(selected)}"]
    for project in selected:
        total, status = _total_and_status(project)
        lines.append(f"ITEM id={project.ident} total={total} status={status}")
    return lines


def leaderboard(projects, limit):
    """Rank by total descending, breaking equal totals by identifier ascending."""
    ranked = sorted(projects, key=lambda project: (-_total_and_status(project)[0], project.ident))
    chosen = ranked[:limit]
    lines = [f"OK LEADERBOARD count={len(chosen)}"]
    rank = 1
    while rank <= len(chosen):
        project = chosen[rank - 1]
        lines.append(f"RANK {rank} id={project.ident} total={_total_and_status(project)[0]}")
        rank += 1
    return lines
