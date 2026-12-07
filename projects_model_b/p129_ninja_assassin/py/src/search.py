"""Predicate filtering, multi-key sorting and leaderboard projection."""
from domain import canonical
from lexer import LexError, parse_choice, parse_uint, parse_zone, validate_keys

SORT_KEYS = {"ID", "THREAT", "STEALTH", "BOUNTY"}
METRICS = {"THREAT", "STEALTH", "BOUNTY"}


def select_targets(targets, zone=None, min_threat=None, max_threat=None, status=None):
    """Apply inclusive predicate filters without mutating source entities."""
    selected = []
    for target in targets:
        if zone is not None and target.zone != zone:
            continue
        if status is not None and target.status != status:
            continue
        if min_threat is not None and target.threat < min_threat:
            continue
        if max_threat is not None and target.threat > max_threat:
            continue
        selected.append(target)
    return selected


def sort_targets(targets, metric, order):
    """Sort by a primary key with an unconditional ascending id tie-break."""
    metric = metric.lower()
    if metric == "id":
        return sorted(targets, key=lambda target: target.id, reverse=(order == "desc"))
    descending = order == "desc"
    if descending:
        return sorted(targets, key=lambda target: (-getattr(target, metric), target.id))
    return sorted(targets, key=lambda target: (getattr(target, metric), target.id))


def run_filter(targets, tokens):
    """Decode FILTER arguments, scan the registry and render a result block."""
    validate_keys(tokens, set(), {"zone", "min_threat", "max_threat", "status", "sort", "order", "limit"})
    zone = parse_zone(tokens["zone"]) if "zone" in tokens else None
    status = parse_choice(tokens["status"], {"ACTIVE", "NEUTRALIZED", "EVADED"}) if "status" in tokens else None
    minimum = parse_uint(tokens["min_threat"], 0, 1000) if "min_threat" in tokens else None
    maximum = parse_uint(tokens["max_threat"], 0, 1000) if "max_threat" in tokens else None
    if minimum is not None and maximum is not None and minimum > maximum:
        raise LexError("RANGE")
    metric = parse_choice(tokens["sort"], SORT_KEYS) if "sort" in tokens else "ID"
    order = parse_choice(tokens["order"], {"ASC", "DESC"}).lower() if "order" in tokens else "asc"
    limit = parse_uint(tokens["limit"], 1, 1000) if "limit" in tokens else 1000
    rows = select_targets(targets, zone, minimum, maximum, status)
    rows = sort_targets(rows, metric, order)[:limit]
    return [f"FILTER count={len(rows)}"] + [canonical(row) for row in rows]


def run_leaderboard(targets, tokens):
    """Render the top-K targets by bounty, threat or stealth."""
    validate_keys(tokens, set(), {"metric", "k"})
    metric = parse_choice(tokens["metric"], METRICS).lower() if "metric" in tokens else "bounty"
    k = parse_uint(tokens["k"], 1, 20) if "k" in tokens else 3
    rows = sorted(targets, key=lambda target: (-getattr(target, metric), target.id))[:k]
    lines = [f"LEADERBOARD metric={metric} k={k}"]
    for rank, target in enumerate(rows, 1):
        lines.append(f"RANK {rank} id={target.id} value={getattr(target, metric)}")
    return lines
