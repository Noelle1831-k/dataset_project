"""Integer statistical rollups and canonical output formatters."""

from domain import ALERT, SAFE, WATCH


def alert_count(registry):
    """Count currently alerting assets for mutation acknowledgements."""
    return registry.alert_count()


def summary(registry):
    """Build exact integer posture metrics without floating point."""
    total = registry.size()
    safe, watch, alert = registry.state_counts()
    scores = sorted(asset.risk() for asset in registry.all_assets())
    if total == 0:
        return {"total": 0, "safe": 0, "watch": 0, "alert": 0,
                "mean": 0, "median": 0, "p90": 0, "max": 0}
    mean = sum(scores) // total
    median = scores[total // 2]
    index = (90 * total + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= total:
        index = total - 1
    return {
        "total": total,
        "safe": safe,
        "watch": watch,
        "alert": alert,
        "mean": mean,
        "median": median,
        "p90": scores[index],
        "max": scores[-1],
    }


def format_summary(values):
    """Render one canonical SUMMARY line."""
    return ("SUMMARY total={total} safe={safe} watch={watch} alert={alert} "
            "mean={mean} median={median} p90={p90} max={max}").format(**values)


def format_asset(asset):
    """Render one FILTER result row."""
    return "ASSET id={} kind={} risk={} status={}".format(
        asset.asset_id, asset.kind, asset.risk(), asset.status())


def format_rank(rank, asset):
    """Render one leaderboard row with a one-based rank."""
    return "RANK rank={} id={} risk={} status={}".format(
        rank, asset.asset_id, asset.risk(), asset.status())


def format_report(asset):
    """Render a full asset posture report."""
    return ("REPORT id={} kind={} criticality={} exposure={} threat={} "
            "risk={} status={}").format(
                asset.asset_id, asset.kind, asset.criticality, asset.exposure,
                asset.threat, asset.risk(), asset.status())


def state_label(score):
    """Expose a status label from a raw score."""
    if score >= 7000:
        return ALERT
    if score >= 4000:
        return WATCH
    return SAFE
