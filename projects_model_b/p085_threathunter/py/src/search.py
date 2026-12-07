"""Predicate filtering, deterministic sorting, and top-K leaderboards."""

from lexer import (InputError, bounded, decode_int, decode_text, ensure_known,
                   parse_args)
from domain import risk_score, validate_status


FILTER_KEYS = {
    "severity_min", "severity_max", "confidence_min", "confidence_max",
    "status", "source", "host", "sort", "limit",
}
SORTS = (
    "id_asc", "id_desc", "risk_asc", "risk_desc", "confidence_asc",
    "confidence_desc", "severity_asc", "severity_desc",
)
LEADERBOARD_KEYS = {"top"}


def parse_filter(tokens):
    """Decode and range-check a FILTER specification."""
    args = parse_args(tokens)
    ensure_known(args, FILTER_KEYS)
    spec = {
        "severity_min": bounded(decode_int(args["severity_min"]), 1, 5)
        if "severity_min" in args else None,
        "severity_max": bounded(decode_int(args["severity_max"]), 1, 5)
        if "severity_max" in args else None,
        "confidence_min": bounded(decode_int(args["confidence_min"]), 0, 100)
        if "confidence_min" in args else None,
        "confidence_max": bounded(decode_int(args["confidence_max"]), 0, 100)
        if "confidence_max" in args else None,
        "status": validate_status(args["status"]) if "status" in args else None,
        "source": decode_text(args["source"]) if "source" in args else None,
        "host": decode_text(args["host"]) if "host" in args else None,
        "sort": args.get("sort", "id_asc"),
        "limit": bounded(decode_int(args.get("limit", "100")), 0, 1000),
    }
    if spec["sort"] not in SORTS:
        raise InputError("BAD_ARG")
    return spec


def matches(record, spec):
    """Apply inclusive range and exact-field predicates."""
    if spec["severity_min"] is not None and record["severity"] < spec["severity_min"]:
        return False
    if spec["severity_max"] is not None and record["severity"] > spec["severity_max"]:
        return False
    if spec["confidence_min"] is not None and record["confidence"] < spec["confidence_min"]:
        return False
    if spec["confidence_max"] is not None and record["confidence"] > spec["confidence_max"]:
        return False
    for field in ("status", "source", "host"):
        if spec[field] is not None and record[field] != spec[field]:
            return False
    return True


def _ordered(records, mode):
    """Sort records using explicit multi-key tie-breakers."""
    if mode == "id_asc":
        return sorted(records, key=lambda item: item["id"])
    if mode == "id_desc":
        return sorted(records, key=lambda item: item["id"], reverse=True)
    if mode == "risk_desc":
        return sorted(records, key=lambda item: (-risk_score(item), item["id"]))
    if mode == "risk_asc":
        return sorted(records, key=lambda item: (risk_score(item), item["id"]))
    if mode == "confidence_desc":
        return sorted(records, key=lambda item: (-item["confidence"], item["id"]))
    if mode == "confidence_asc":
        return sorted(records, key=lambda item: (item["confidence"], item["id"]))
    if mode == "severity_desc":
        return sorted(records, key=lambda item: (-item["severity"], item["id"]))
    return sorted(records, key=lambda item: (item["severity"], item["id"]))


def filter_records(records, spec):
    """Select matching records, sort them, and apply the output limit."""
    selected = [record for record in records if matches(record, spec)]
    return _ordered(selected, spec["sort"])[:spec["limit"]]


def parse_leaderboard(tokens):
    """Decode the optional top-K count."""
    args = parse_args(tokens)
    ensure_known(args, LEADERBOARD_KEYS)
    return bounded(decode_int(args.get("top", "3")), 1, 20)


def rank_records(records, top):
    """Rank by descending risk with id ascending as the tie-breaker."""
    ordered = sorted(records, key=lambda item: (-risk_score(item), item["id"]))
    return ordered[:top]
