"""Indexed repository for project quality records."""
from typing import Iterable

from domain import Project


class Registry:
    """Dictionary-backed entity store with deterministic enumeration."""

    def __init__(self) -> None:
        self._items: dict[str, Project] = {}

    def get(self, project_id: str) -> Project | None:
        """Look up one project by id."""
        return self._items.get(project_id)

    def add(self, project: Project) -> bool:
        """Insert a project, rejecting duplicate ids."""
        if project.project_id in self._items:
            return False
        self._items[project.project_id] = project
        return True

    def replace(self, project: Project) -> bool:
        """Replace an existing project without changing its id."""
        if project.project_id not in self._items:
            return False
        self._items[project.project_id] = project
        return True

    def remove(self, project_id: str) -> bool:
        """Delete a project and report whether it existed."""
        if project_id not in self._items:
            return False
        del self._items[project_id]
        return True

    def all(self) -> list[Project]:
        """Return every record in ascending id order."""
        return [self._items[key] for key in sorted(self._items)]

    def replace_all(self, projects: Iterable[Project]) -> None:
        """Restore a complete snapshot into the repository."""
        self._items = {project.project_id: project for project in projects}

    def count(self) -> int:
        """Return the number of registered projects."""
        return len(self._items)
