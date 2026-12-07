"""Predicate filtering, deterministic sorting, and row formatting."""
from __future__ import annotations

from dataclasses import dataclass

from domain import Device, ORDERS, SORTS, STATUSES, KINDS
from lexer import CommandError, decode_int, decode_options
from registry import Repository


@dataclass
class FilterSpec:
    kind: str | None = None
    status: str | None = None
    min_score: int = 0
    max_score: int = 1000
    sort_key: str = "id"
    order: str = "asc"
    limit: int = 10


def parse_filter(tokens: list[str]) -> FilterSpec:
    """Translate filter options into a fully validated query object."""
    options = decode_options(tokens)
    allowed = {"class", "status", "min", "max", "sort", "order", "limit"}
    if any(key not in allowed for key in options):
        raise CommandError("BAD_FILTER")
    spec = FilterSpec()
    if "class" in options:
        if options["class"] not in KINDS:
            raise CommandError("BAD_FILTER")
        spec.kind = options["class"]
    if "status" in options:
        if options["status"] not in STATUSES:
            raise CommandError("BAD_FILTER")
        spec.status = options["status"]
    if "min" in options:
        spec.min_score = decode_int(options["min"], 0, 1000, "BAD_FILTER")
    if "max" in options:
        spec.max_score = decode_int(options["max"], 0, 1000, "BAD_FILTER")
    if spec.min_score > spec.max_score:
        raise CommandError("BAD_FILTER")
    if "sort" in options:
        if options["sort"] not in SORTS:
            raise CommandError("BAD_FILTER")
        spec.sort_key = options["sort"]
    if "order" in options:
        if options["order"] not in ORDERS:
            raise CommandError("BAD_FILTER")
        spec.order = options["order"]
    if "limit" in options:
        spec.limit = decode_int(options["limit"], 1, 50, "BAD_FILTER")
    return spec


def _matches(device: Device, spec: FilterSpec) -> bool:
    if spec.kind is not None and device.kind != spec.kind:
        return False
    if spec.status is not None and device.status != spec.status:
        return False
    return spec.min_score <= device.score <= spec.max_score


def _sort_key(device: Device, spec: FilterSpec) -> tuple:
    if spec.sort_key == "id":
        return (device.id,)
    value = device.score if spec.sort_key == "score" else device.risk
    primary = -value if spec.order == "desc" else value
    return (primary, device.id)


def handle_filter(repository: Repository, tokens: list[str]) -> None:
    """Print the matched total and up to limit rows in canonical order."""
    spec = parse_filter(tokens)
    matched = [d for d in repository.all_devices() if _matches(d, spec)]
    reverse = spec.sort_key == "id" and spec.order == "desc"
    matched.sort(key=lambda d: _sort_key(d, spec), reverse=reverse)
    print(f"OK FILTER count={len(matched)}")
    for device in matched[:spec.limit]:
        print(f"DEV id={device.id} kind={device.kind} score={device.score} "
              f"status={device.status} risk={device.risk} scans={device.scans}")
