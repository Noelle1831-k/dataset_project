"""Predicate filtering, range scans, ranking, and deterministic ordering."""


def asset_matches(asset, kind, status, min_risk, max_risk):
    """Evaluate all optional predicates with inclusive/ exclusive ranges."""
    if kind is not None and asset.kind != kind:
        return False
    if status is not None and asset.status() != status:
        return False
    score = asset.risk()
    if min_risk is not None and score < min_risk:
        return False
    if max_risk is not None and score >= max_risk:
        return False
    return True


def filter_assets(registry, kind=None, status=None, min_risk=None, max_risk=None):
    """Scan the repository and return ascending-ID matches."""
    selected = []
    for asset in registry.all_assets():
        if asset_matches(asset, kind, status, min_risk, max_risk):
            selected.append(asset)
    selected.sort(key=lambda item: item.asset_id)
    return selected


def leaderboard_assets(registry, limit):
    """Sort by descending risk then ascending ID, returning top K."""
    if registry.size() == 0:
        return []
    ranked = sorted(registry.all_assets(), key=lambda item: (-item.risk(), item.asset_id))
    return ranked[:limit]


def risk_extremes(registry):
    """Return minimum and maximum risk, or (0, 0) for an empty registry."""
    if registry.size() == 0:
        return 0, 0
    scores = [asset.risk() for asset in registry.all_assets()]
    return min(scores), max(scores)
