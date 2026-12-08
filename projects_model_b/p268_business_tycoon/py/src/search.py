"""Predicate filtering, deterministic ranking, and top-K selection."""

SORT_KEYS = ("skill", "salary", "id")


def filter_staff(employees, role=None):
    """Keep employees matching an optional role predicate."""
    if role is None:
        return list(employees)
    return [employee for employee in employees if employee.role == role]


def sort_staff(employees, sort_key="skill"):
    """Order staff with explicit multi-key tie breakers."""
    if sort_key == "id":
        return sorted(employees, key=lambda employee: employee.id)
    if sort_key == "salary":
        return sorted(
            employees,
            key=lambda employee: (-employee.salary, -employee.skill, employee.id),
        )
    return sorted(
        employees,
        key=lambda employee: (-employee.skill, -employee.salary, employee.id),
    )


def leaderboard(employees, role, sort_key, top):
    """Filter, rank, and truncate the requested employee view."""
    eligible = filter_staff(employees, role)
    ranked = sort_staff(eligible, sort_key)
    return ranked[:top]
