def collect_stats(engine):
    total_bytes = 0
    denied = 0
    for event in engine.events:
        total_bytes += event["bytes"]
        if event["action"] == "deny":
            denied += 1
    pending = 0
    for alert in engine.alerts:
        if not alert["acked"]:
            pending += 1
    values = sorted(event["bytes"] for event in engine.events)
    if values:
        average = total_bytes // len(values)
        median = values[(len(values) - 1) // 2]
    else:
        average = 0
        median = 0
    return {
        "events": len(engine.events),
        "rules": len(engine.rules),
        "alerts": len(engine.alerts),
        "pending": pending,
        "bytes": total_bytes,
        "avg": average,
        "median": median,
        "deny": denied,
    }


def format_stats(stats):
    return (
        "OK STATS events=%d rules=%d alerts=%d pending=%d bytes=%d avg=%d "
        "median=%d deny=%d" % (
            stats["events"], stats["rules"], stats["alerts"],
            stats["pending"], stats["bytes"], stats["avg"],
            stats["median"], stats["deny"],
        )
    )


def cmd_stats(engine, tokens, out):
    if len(tokens) != 1:
        out.append("ERR SYNTAX")
        return
    out.append(format_stats(collect_stats(engine)))
