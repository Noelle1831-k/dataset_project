"""Predicate scanning and multi-key ranking over project records."""
from domain import Project, field_value
from metrics import compute_score


def filter_projects(
    projects: list[Project], field_name: str, minimum: int, maximum: int
) -> list[Project]:
    """Keep projects whose selected metric lies in the inclusive range."""
    matched = [
        project
        for project in projects
        if minimum <= field_value(project, field_name) <= maximum
    ]
    return sorted(matched, key=lambda project: project.project_id)


def leaderboard(projects: list[Project], limit: int) -> list[Project]:
    """Sort by score desc, complexity asc, id asc and slice top K."""
    ordered = sorted(
        projects,
        key=lambda project: (-compute_score(project), project.complexity, project.project_id),
    )
    return ordered[:limit]
