"""Domain entities, metric bounds, and invariant-preserving updates."""
from dataclasses import dataclass, replace

FIELDS = ("complexity", "duplication", "coverage", "style")
LIMITS = {
    "complexity": (0, 1000),
    "duplication": (0, 10000),
    "coverage": (0, 10000),
    "style": (0, 10000),
}


@dataclass(frozen=True)
class Project:
    """Immutable quality record for one registered project."""
    project_id: str
    complexity: int
    duplication: int
    coverage: int
    style: int


def field_value(project: Project, field_name: str) -> int:
    """Read a metric field by its protocol name."""
    return int(getattr(project, field_name))


def field_bounds(field_name: str) -> tuple[int, int] | None:
    """Return inclusive bounds for a known metric field."""
    return LIMITS.get(field_name)


def in_bounds(field_name: str, value: int) -> bool:
    """Check one metric value against the field's inclusive limits."""
    bounds = field_bounds(field_name)
    return bounds is not None and bounds[0] <= value <= bounds[1]


def build_project(project_id: str, values: dict[str, int]) -> Project:
    """Construct a project from already decoded metrics."""
    return Project(
        project_id,
        values["complexity"],
        values["duplication"],
        values["coverage"],
        values["style"],
    )


def set_field(project: Project, field_name: str, value: int) -> Project:
    """Return a new project carrying one validated metric change."""
    if not in_bounds(field_name, value):
        raise ValueError("metric outside field bounds")
    return replace(project, **{field_name: value})


def clone_project(project: Project) -> Project:
    """Snapshots are immutable, but this keeps repository copying explicit."""
    return replace(project)
