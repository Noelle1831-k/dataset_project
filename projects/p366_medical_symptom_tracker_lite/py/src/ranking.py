"""Integer risk scoring and deterministic top-K selection."""

import parser
import store

RISK_SCALE = 1000
RISK_DEN = 1440
K_MIN = 1
K_MAX = 100


def risk_score(item):
    """Severity dominates; duration adds a fraction of 1000 basis units."""
    return item["severity"] * RISK_SCALE + (item["duration"] * RISK_SCALE) // RISK_DEN


def rank_key(item):
    """Risk desc, severity desc, duration desc, id asc."""
    return (-risk_score(item), -item["severity"], -item["duration"], item["id"])


def select_top(ctx, k):
    """Sort the whole ledger, then truncate to the requested depth."""
    records = list(ctx["store"]["records"])
    ordered = sorted(records, key=rank_key)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def handle_rank(ctx, toks):
    """RANK <k> emits 'K <id> <risk>' rows followed by END <count>."""
    k = parser.parse_range(toks[1], K_MIN, K_MAX)
    if k is None:
        return ["ERR BAD_K"]
    rows = select_top(ctx, k)
    out = []
    index = 0
    while index < len(rows):
        item = rows[index]
        out.append("K {0} {1}".format(item["id"], risk_score(item)))
        index += 1
    out.append("END " + str(len(rows)))
    return out
