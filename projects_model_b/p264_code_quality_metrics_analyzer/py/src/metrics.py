"""Exact-integer quality scoring, alerts, and canonical output rendering."""
from domain import Project


def compute_score(project: Project) -> int:
    """Return a 0..1000 weighted quality score using floor division."""
    complexity_score = 10000 - project.complexity * 10
    raw = (
        project.coverage * 35
        + project.style * 25
        + (10000 - project.duplication) * 25
        + complexity_score * 15
    )
    return raw // 1000


def grade_for(score: int) -> str:
    """Map a numeric score to a fixed quality band."""
    if score >= 850:
        return "excellent"
    if score >= 700:
        return "healthy"
    if score >= 500:
        return "watch"
    return "critical"


def alerts_for(project: Project) -> list[str]:
    """Produce the ordered alert codes that cross policy thresholds."""
    alerts: list[str] = []
    if project.duplication >= 3000:
        alerts.append("DUP")
    if project.coverage < 7000:
        alerts.append("COV")
    if project.style < 7500:
        alerts.append("STYLE")
    if project.complexity >= 750:
        alerts.append("CMPLX")
    return alerts


def mutation_line(action: str, project: Project, field_name: str = "", value: int = 0) -> str:
    """Render a successful register or update acknowledgement."""
    base = f"OK {action} id={project.project_id}"
    if field_name:
        base += f" field={field_name} value={value}"
    return f"{base} score={compute_score(project)} grade={grade_for(compute_score(project))}"


def report_line(project: Project) -> str:
    """Render the one-line quality report for a project."""
    score = compute_score(project)
    alerts = alerts_for(project)
    alert_text = ",".join(alerts) if alerts else "NONE"
    return (
        f"REPORT id={project.project_id} complexity={project.complexity} "
        f"duplication={project.duplication} coverage={project.coverage} "
        f"style={project.style} score={score} grade={grade_for(score)} alerts={alert_text}"
    )


def project_line(project: Project) -> str:
    """Render a filter result row without policy alerts."""
    return (
        f"PROJECT id={project.project_id} complexity={project.complexity} "
        f"duplication={project.duplication} coverage={project.coverage} "
        f"style={project.style} score={compute_score(project)} "
        f"grade={grade_for(compute_score(project))}"
    )


def rank_line(rank: int, project: Project) -> str:
    """Render one leaderboard entry with its stable ordinal."""
    return f"RANK {rank} id={project.project_id} score={compute_score(project)}"


def rollback_line(applied: int, remaining: int) -> str:
    """Render rollback progress and the remaining journal depth."""
    return f"ROLLBACK applied={applied} history={remaining}"
