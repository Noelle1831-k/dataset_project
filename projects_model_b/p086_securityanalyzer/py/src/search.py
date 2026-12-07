"""Predicate filtering, multi-key ordering and top-K ranking."""

from domain import SEV_WEIGHTS


def collect_rows(registry):
    """Flatten every finding in id order for deterministic scans."""
    rows = []
    for asset_id in registry.asset_ids():
        asset = registry.assets[asset_id]
        for cve in sorted(asset.findings):
            rows.append(asset.findings[cve])
    return rows


def row_key(row):
    """Canonical order: cvss desc, weight desc, cve asc, asset asc."""
    return (-row.cvss, -SEV_WEIGHTS[row.sev], row.cve, row.asset_id)


def filter_rows(registry, sev=None, asset_id=None, status=None, cvss_min=None):
    """Apply optional predicates and return the sorted survivor set."""
    rows = []
    for row in collect_rows(registry):
        if sev is not None and row.sev != sev:
            continue
        if asset_id is not None and row.asset_id != asset_id:
            continue
        if status is not None and row.status != status:
            continue
        if cvss_min is not None and row.cvss < cvss_min:
            continue
        rows.append(row)
    rows.sort(key=row_key)
    return rows


def leaderboard(registry, limit):
    """Rank assets by residual risk, open count, then id."""
    ranked = []
    for asset_id in registry.asset_ids():
        asset = registry.assets[asset_id]
        ranked.append((asset.risk(), len(asset.open_rows()), asset_id, asset))
    ranked.sort(key=lambda item: (-item[0], -item[1], item[2]))
    if limit < len(ranked):
        ranked = ranked[:limit]
    return ranked


def row_totals(rows):
    """Aggregate matched rows into (open_count, risk_sum)."""
    opened = 0
    risk_total = 0
    for row in rows:
        risk_total += row.risk()
        if row.status == "open":
            opened += 1
    return opened, risk_total
