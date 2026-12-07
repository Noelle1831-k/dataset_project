"""Aggregate vacation metrics and canonical report rendering."""

from __future__ import annotations

from domain import APPROVED, DomainError
from lexer import parse_i64, require_keys


def basis_points(used: int, capacity: int) -> int:
    """Floor utilization in basis points without floating arithmetic."""
    if capacity <= 0:
        return 0
    return used * 10000 // capacity


def summary_report(registry):
    """Render organization-wide and per-department vacation totals."""
    counts = registry.counts_by_status()
    approved_days = sum(
        request.days for request in registry.requests.values()
        if request.status == APPROVED
    )
    used_total = sum(employee.used for employee in registry.employees.values())
    capacity = sum(employee.capacity() for employee in registry.employees.values())
    lines = [
        f"OK REPORT employees={len(registry.employees)} "
        f"requests={len(registry.requests)} pending={counts['PENDING']} "
        f"approved={counts['APPROVED']} rejected={counts['REJECTED']} "
        f"cancelled={counts['CANCELLED']} approved_days={approved_days} "
        f"used_total={used_total} utilization_bp={basis_points(used_total, capacity)}"
    ]
    departments = {}
    for employee in registry.employees.values():
        item = departments.setdefault(employee.dept, [0, 0, 0])
        item[0] += 1
        item[1] += employee.used
        item[2] += employee.capacity()
    for dept in sorted(departments):
        people, used, cap = departments[dept]
        lines.append(
            f"DEPT dept={dept} employees={people} used={used} capacity={cap} "
            f"utilization_bp={basis_points(used, cap)}"
        )
    return lines


def leaderboard_report(registry, top: int):
    """Render the top employees by approved vacation days used."""
    ranked = sorted(registry.employees.values(), key=lambda item: (-item.used, item.emp))
    shown = ranked[:top]
    lines = [f"OK REPORT mode=leaderboard count={len(shown)} top={top}"]
    for index, employee in enumerate(shown, start=1):
        lines.append(
            f"RANK rank={index} emp={employee.emp} dept={employee.dept} "
            f"used={employee.used} balance={employee.balance} "
            f"capacity={employee.capacity()} "
            f"utilization_bp={basis_points(employee.used, employee.capacity())}"
        )
    return lines


def render_report(registry, args: dict):
    """Dispatch summary or leaderboard report modes."""
    require_keys(args, (), ("mode", "top"))
    mode = args.get("mode", "summary").lower()
    if mode == "summary":
        if "top" in args:
            raise DomainError("ARG")
        return summary_report(registry)
    if mode == "leaderboard":
        top = parse_i64(args.get("top", "3"), 1, 20)
        return leaderboard_report(registry, top)
    raise DomainError("ARG")
