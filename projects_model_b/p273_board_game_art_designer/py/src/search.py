"""Predicate filtering, stable multi-key ordering, and top-K leaderboards."""
from domain import KINDS, STATUSES, DomainError, canonical
from lexer import decode_int
from metrics import format_asset, format_rank

FILTER_KEYS = {"kind", "status", "min_score", "max_score", "sort", "order"}
LEADER_KEYS = {"n", "kind", "status"}


def prepare(fields, allowed):
    """Validate field names and normalize common predicates."""
    if any(key not in allowed for key in fields):
        raise DomainError("BAD_ARG")
    result = {}
    if "kind" in fields:
        result["kind"] = canonical(fields["kind"].upper(), KINDS, "kind")
    if "status" in fields:
        result["status"] = canonical(fields["status"].upper(), STATUSES, "status")
    return result


def select_assets(assets, kind, status, low, high):
    """Apply equality and inclusive score-range predicates."""
    selected = []
    for asset in assets:
        if kind is not None and asset.kind != kind:
            continue
        if status is not None and asset.status != status:
            continue
        if asset.score < low or asset.score > high:
            continue
        selected.append(asset)
    return selected


def filtered(registry, fields):
    """Filter and sort assets, returning protocol lines."""
    pred = prepare(fields, FILTER_KEYS)
    low = decode_int(fields["min_score"]) if "min_score" in fields else 0
    high = decode_int(fields["max_score"]) if "max_score" in fields else 1000
    if low is None or high is None or low < 0 or high > 1000 or low > high:
        raise DomainError("BAD_ARG")
    sort_key = fields.get("sort", "id").lower()
    order = fields.get("order", "asc").lower()
    if sort_key not in ("id", "score", "complexity") or order not in ("asc", "desc"):
        raise DomainError("BAD_ARG")
    chosen = select_assets(registry.all_assets(), pred.get("kind"), pred.get("status"), low, high)
    chosen.sort(key=lambda asset: asset.id)
    if sort_key != "id":
        chosen.sort(key=lambda asset: getattr(asset, sort_key), reverse=(order == "desc"))
    lines = [f"FILTER count={len(chosen)}"]
    lines.extend(format_asset(asset) for asset in chosen)
    return lines


def leaderboard(registry, fields):
    """Rank the top assets by score, complexity, then id."""
    pred = prepare(fields, LEADER_KEYS)
    n = decode_int(fields["n"]) if "n" in fields else 3
    if n is None or n < 1 or n > 20:
        raise DomainError("BAD_ARG")
    chosen = select_assets(registry.all_assets(), pred.get("kind"), pred.get("status"), 0, 1000)
    chosen.sort(key=lambda asset: asset.id)
    chosen.sort(key=lambda asset: asset.complexity, reverse=True)
    chosen.sort(key=lambda asset: asset.score, reverse=True)
    chosen = chosen[:n]
    lines = [f"LEADERBOARD count={len(chosen)}"]
    for index, asset in enumerate(chosen, 1):
        lines.append(format_rank(index, asset))
    return lines
