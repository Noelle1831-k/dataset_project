"""Predicate filtering and deterministic top-K leaderboard queries."""
from typing import Dict, List, Tuple
from domain import ErrorRecord, valid_severity, valid_status
from lexer import ParseError, decode_int, decode_name, require_keys
from registry import Registry

FILTER_KEYS = ("project", "module", "severity", "status")
BOARD_KEYS = FILTER_KEYS + ("k",)


def parse_filters(args: Dict[str, str], allow_empty: bool = False) -> Dict[str, str]:
    """Normalize optional filter fields and reject unknown selectors."""
    require_keys(args, FILTER_KEYS)
    filters: Dict[str, str] = {}
    if "project" in args:
        filters["project"] = decode_name(args["project"], 20)
    if "module" in args:
        filters["module"] = decode_name(args["module"], 20)
    if "severity" in args:
        value = decode_name(args["severity"])
        if not valid_severity(value):
            raise ParseError("ARG")
        filters["severity"] = value
    if "status" in args:
        value = decode_name(args["status"])
        if not valid_status(value):
            raise ParseError("ARG")
        filters["status"] = value
    if not filters and not allow_empty:
        raise ParseError("ARG")
    return filters


def matches(record: ErrorRecord, filters: Dict[str, str]) -> bool:
    """Evaluate the conjunction of active selectors."""
    if "project" in filters and record.project != filters["project"]:
        return False
    if "module" in filters and record.module != filters["module"]:
        return False
    if "severity" in filters and record.severity != filters["severity"]:
        return False
    if "status" in filters and record.status != filters["status"]:
        return False
    return True


def sort_key(record: ErrorRecord, tick: int) -> Tuple[int, int, str]:
    """Score descending, occurrences descending, then id ascending."""
    return (-record.score(tick), -record.occurrences, record.error_id)


def filter_records(registry: Registry, args: Dict[str, str]) -> List[str]:
    """Render all matching records in stable ranked order."""
    filters = parse_filters(args)
    chosen = [item for item in registry.all() if matches(item, filters)]
    chosen.sort(key=lambda item: sort_key(item, registry.tick))
    lines = ["MATCH n=%d" % len(chosen)]
    for item in chosen:
        lines.append("ROW id=%s project=%s module=%s severity=%s status=%s "
                     "occurrences=%d score=%d" % (item.error_id, item.project,
                     item.module, item.severity, item.status, item.occurrences,
                     item.score(registry.tick)))
    return lines


def leaderboard(registry: Registry, args: Dict[str, str]) -> List[str]:
    """Select top K after applying the same filter conjunction."""
    require_keys(args, BOARD_KEYS, ("k",))
    top_k = decode_int(args["k"], 1, 100)
    filters = parse_filters({key: value for key, value in args.items() if key != "k"},
                            allow_empty=True)
    chosen = [item for item in registry.all() if matches(item, filters)]
    chosen.sort(key=lambda item: sort_key(item, registry.tick))
    lines = ["COUNT n=%d" % len(chosen)]
    for index, item in enumerate(chosen[:top_k], 1):
        lines.append("RANK rank=%d id=%s severity=%s score=%d"
                     % (index, item.error_id, item.severity, item.score(registry.tick)))
    return lines
