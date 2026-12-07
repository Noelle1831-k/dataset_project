from parser import parse_int


def aggregate_sources(engine):
    stats = {}
    event_sources = {}
    for event in engine.events:
        source = event["src"]
        event_sources[event["id"]] = source
        if source not in stats:
            stats[source] = {
                "src": source,
                "bytes": 0,
                "denied": 0,
                "alerts": 0,
                "pending": 0,
                "severity": 0,
            }
        row = stats[source]
        row["bytes"] += event["bytes"]
        if event["action"] == "deny":
            row["denied"] += 1
    for alert in engine.alerts:
        source = event_sources.get(alert["event_id"])
        if source is None or source not in stats:
            continue
        row = stats[source]
        row["alerts"] += 1
        row["severity"] += alert["severity"]
        if not alert["acked"]:
            row["pending"] += 1
    rows = []
    for row in stats.values():
        score = row["bytes"] // 1000
        score += row["denied"] * 20
        score += row["pending"] * 10
        score += row["severity"] * 25
        row["score"] = score
        rows.append(row)
    return rows


def rank_rows(rows):
    rows.sort(key=lambda row: (-row["score"], -row["pending"], row["src"]))
    return rows


def cmd_rank(engine, tokens, out):
    if len(tokens) != 2:
        out.append("ERR SYNTAX")
        return
    limit = parse_int(tokens[1], 1, 1000000)
    if limit is None:
        out.append("ERR ARG")
        return
    rows = rank_rows(aggregate_sources(engine))
    count = min(limit, len(rows))
    out.append("OK RANK " + str(count))
    for position in range(count):
        row = rows[position]
        out.append("R %d %s %d %d %d %d" % (
            position + 1, row["src"], row["score"],
            row["alerts"], row["pending"], row["bytes"],
        ))
