"""Display and predicate-based range scans over the flow store."""

from parser import MAX_BYTES, MAX_PORT, classify_error, expect_count, parse_bounded
from store import risk_band, risk_score


def show_flow(store, tokens):
    if not expect_count(tokens, 2):
        return ["ERR ARGS"]
    flow_id = parse_bounded(tokens, 1, 1, 1000000000)
    if flow_id is None:
        return [classify_error(tokens, 1, 1, 1000000000)]
    flow = store.get(flow_id)
    if flow is None:
        return ["ERR NOENT"]
    score = risk_score(flow)
    line = "FLOW %d %s %s %d %d %d %d %s" % (
        flow["id"],
        flow["src"],
        flow["dst"],
        flow["port"],
        flow["bytes"],
        flow["flags"],
        score,
        risk_band(score),
    )
    return [line]


def scan_port(tokens):
    if tokens[1] == "ALL":
        return None
    port = parse_bounded(tokens, 1, 1, MAX_PORT)
    return port


def filter_flows(store, tokens):
    if not expect_count(tokens, 3):
        return ["ERR ARGS"]
    port = scan_port(tokens)
    if port is None:
        code = classify_error(tokens, 1, 1, MAX_PORT)
        if tokens[1] != "ALL" and code is not None:
            return [code]
    min_bytes = parse_bounded(tokens, 2, 0, MAX_BYTES)
    if min_bytes is None:
        return [classify_error(tokens, 2, 0, MAX_BYTES)]
    matches = []
    for flow_id in store.id_list():
        flow = store.get(flow_id)
        if flow["bytes"] < min_bytes:
            continue
        if port is not None and flow["port"] != port:
            continue
        matches.append(flow)
    lines = ["Q %d" % len(matches)]
    for flow in matches:
        score = risk_score(flow)
        lines.append(
            "ROW %d %s %d %d %d" % (flow["id"], flow["src"], flow["port"], flow["bytes"], score)
        )
    return lines
