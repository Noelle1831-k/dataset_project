"""Deterministic multi-key ranking with full tie-breaking."""

from parser import MAX_COUNT, classify_error, expect_count, parse_bounded
from store import risk_score


def rank_key(flow):
    score = risk_score(flow)
    return (-score, -flow["bytes"], flow["id"])


def ranked_flows(store, limit):
    flows = store.all_flows()
    flows.sort(key=rank_key)
    if limit < len(flows):
        return flows[:limit]
    return flows


def top_flows(store, tokens):
    if not expect_count(tokens, 2):
        return ["ERR ARGS"]
    limit = parse_bounded(tokens, 1, 1, MAX_COUNT)
    if limit is None:
        return [classify_error(tokens, 1, 1, MAX_COUNT)]
    flows = ranked_flows(store, limit)
    lines = ["TOP %d" % len(flows)]
    rank = 0
    for flow in flows:
        rank += 1
        lines.append("RANK %d %d %d %d" % (rank, flow["id"], risk_score(flow), flow["bytes"]))
    return lines
