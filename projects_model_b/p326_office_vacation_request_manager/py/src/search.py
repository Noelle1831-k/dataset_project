"""Request filtering, multi-key ordering, and top-K selection."""

from __future__ import annotations

from domain import DomainError, parse_status
from lexer import require_keys

SORT_MODES = ("start", "req", "days", "emp")


def _order_key(request, mode: str):
    """Build a deterministic sort key for a request row."""
    if mode == "req":
        return (request.req,)
    if mode == "days":
        return (-request.days, request.req)
    if mode == "emp":
        return (request.emp, request.req)
    return (request.start_ord, request.req)


def filter_requests(registry, args: dict):
    """Render the filtered request table as protocol rows."""
    require_keys(args, (), ("req", "emp", "status", "dept", "sort"))
    wanted_req = args.get("req")
    wanted_emp = args.get("emp")
    wanted_dept = args.get("dept")
    wanted_status = parse_status(args["status"]) if "status" in args else None
    mode = args.get("sort", "start")
    if mode not in SORT_MODES:
        raise DomainError("ARG")
    selected = []
    for request in registry.requests.values():
        if wanted_req is not None and request.req != wanted_req:
            continue
        if wanted_emp is not None and request.emp != wanted_emp:
            continue
        if wanted_status is not None and request.status != wanted_status:
            continue
        if wanted_dept is not None:
            employee = registry.employees.get(request.emp)
            if employee is None or employee.dept != wanted_dept:
                continue
        selected.append(request)
    selected.sort(key=lambda item: _order_key(item, mode))
    lines = [f"OK FILTER count={len(selected)}"]
    for request in selected:
        lines.append(
            f"ROW req={request.req} emp={request.emp} start={request.start} "
            f"days={request.days} status={request.status} reason={request.reason}"
        )
    return lines
