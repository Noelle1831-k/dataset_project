"""Integer risk scoring and deterministic multi-key asset ranking."""

from query import asset_findings


def asset_score(store, asset):
    raw = 0
    for vuln in asset_findings(store, asset.aid, True):
        raw += vuln.severity * vuln.score_bp * asset.tier
    return raw // 1000


def score_rows(store):
    rows = []
    for aid in store.asset_ids():
        asset = store.asset(aid)
        rows.append((aid, asset_score(store, asset)))
    return rows


def rank_assets(store, k):
    rows = score_rows(store)
    rows.sort(key=lambda row: (-row[1], row[0]))
    if k > len(rows):
        k = len(rows)
    lines = []
    for pos in range(k):
        aid, score = rows[pos]
        lines.append("RANK %d %s %d" % (pos + 1, aid, score))
    lines.append("END %d" % k)
    return lines


def best_asset(store):
    rows = score_rows(store)
    if len(rows) == 0:
        return None
    best = rows[0]
    for row in rows[1:]:
        if row[1] > best[1]:
            best = row
        elif row[1] == best[1] and row[0] < best[0]:
            best = row
    return best
