"""Predicate filtering, deterministic ordering and top-K ranking."""

from typing import Dict, List, Tuple

from domain import MeetingRecord, STATUSES
from lexer import InputError, parse_date, parse_int, valid_name

FILTER_KEYS = {
    "id", "dept", "owner", "status", "date_from", "date_to",
    "min_duration", "max_duration", "min_actions",
}
METRICS = ("score", "density", "attendance", "duration")


def compile_filters(args: dict) -> Dict[str, object]:
    """Validate and compile FILTER/REPORT predicates."""
    unknown = set(args) - FILTER_KEYS
    if unknown:
        raise InputError("ARG", "unknown-filter")
    criteria: Dict[str, object] = {}
    for key, text in args.items():
        if key in ("id", "dept", "owner"):
            criteria[key] = valid_name(text, 32)
        elif key == "status":
            if text not in STATUSES:
                raise InputError("ARG", "bad-status")
            criteria[key] = text
        elif key in ("date_from", "date_to"):
            criteria[key] = parse_date(text)
        else:
            criteria[key] = parse_int(text, 0, 1600)
    lo = criteria.get("date_from")
    hi = criteria.get("date_to")
    if lo is not None and hi is not None and lo > hi:
        raise InputError("RANGE", "date-window")
    dlo = criteria.get("min_duration")
    dhi = criteria.get("max_duration")
    if dlo is not None and dhi is not None and dlo > dhi:
        raise InputError("RANGE", "duration-window")
    return criteria


def matches(record: MeetingRecord, criteria: Dict[str, object]) -> bool:
    """Evaluate every supplied predicate conjunctively."""
    if "id" in criteria and record.id != criteria["id"]:
        return False
    if "dept" in criteria and record.dept != criteria["dept"]:
        return False
    if "owner" in criteria and record.owner != criteria["owner"]:
        return False
    if "status" in criteria and record.status != criteria["status"]:
        return False
    if "date_from" in criteria and record.date < criteria["date_from"]:
        return False
    if "date_to" in criteria and record.date > criteria["date_to"]:
        return False
    if "min_duration" in criteria and record.duration < criteria["min_duration"]:
        return False
    if "max_duration" in criteria and record.duration > criteria["max_duration"]:
        return False
    if "min_actions" in criteria and record.actions < criteria["min_actions"]:
        return False
    return True


def filter_records(records: List[MeetingRecord], args: dict) -> List[MeetingRecord]:
    """Return matching rows ordered by date then id."""
    criteria = compile_filters(args)
    selected = [rec for rec in records if matches(rec, criteria)]
    return sorted(selected, key=lambda rec: (rec.date, rec.id))


def metric_value(record: MeetingRecord, metric: str) -> int:
    """Resolve one supported ranking metric."""
    if metric == "score":
        return record.score()
    if metric == "density":
        return record.density()
    if metric == "attendance":
        return record.attendees
    return record.duration


def leaderboard(records: List[MeetingRecord], args: dict) -> Tuple[str, str, int, List[Tuple[MeetingRecord, int]]]:
    """Rank records by a metric with id-ascending tie breaking."""
    unknown = set(args) - {"metric", "k", "dept"}
    if unknown or "metric" not in args or "k" not in args:
        raise InputError("ARG", "leaderboard-arguments")
    metric = args["metric"]
    if metric not in METRICS:
        raise InputError("ARG", "bad-metric")
    k = parse_int(args["k"], 1, 20)
    dept = None
    if "dept" in args:
        dept = valid_name(args["dept"], 24)
    pool = [rec for rec in records if dept is None or rec.dept == dept]
    ranked = sorted(pool, key=lambda rec: (-metric_value(rec, metric), rec.id))
    return metric, dept or "", min(k, len(ranked)), [(rec, metric_value(rec, metric)) for rec in ranked[:k]]
