"""Indexed project repository with deterministic aggregate counters."""

from lexer import CliError


class Registry:
    """Dictionary-backed project store keyed by case-sensitive id."""

    def __init__(self):
        self.projects = {}

    def add(self, project):
        """Insert a fresh project, rejecting duplicate identifiers."""
        if project.ident in self.projects:
            raise CliError("EXISTS")
        self.projects[project.ident] = project

    def contains(self, ident):
        """Check whether an identifier is currently registered."""
        return ident in self.projects

    def get(self, ident):
        """Look up an existing project or fail with NOT_FOUND."""
        project = self.projects.get(ident)
        if project is None:
            raise CliError("NOT_FOUND")
        return project

    def replace(self, project):
        """Store a modified project under its existing id."""
        self.projects[project.ident] = project

    def restore(self, project):
        """Reinsert a historical project image during rollback."""
        self.projects[project.ident] = project

    def remove(self, ident):
        """Delete an existing project and return its prior image."""
        project = self.get(ident)
        del self.projects[ident]
        return project

    def all_projects(self):
        """Return projects in stable id order."""
        return [self.projects[key] for key in sorted(self.projects)]

    def count(self):
        """Return the number of live projects."""
        return len(self.projects)

    def totals(self):
        """Compute aggregate counters over the current portfolio."""
        summary = {
            "count": 0,
            "budget": 0,
            "spent": 0,
            "progress": 0,
            "risk": 0,
            "done": 0,
            "critical": 0,
        }
        for project in self.projects.values():
            summary["count"] += 1
            summary["budget"] += project.budget
            summary["spent"] += project.spent
            summary["progress"] += project.progress
        return summary
