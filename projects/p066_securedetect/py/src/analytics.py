"""Aggregate statistics over the whole alert table."""

from parser import STATUS_ACTIVE, STATUS_MITIGATED, THREAT_TYPES


def stats_line(store):
    alerts = store.sorted_alerts()
    total = len(alerts)
    active = 0
    mitigated = 0
    sev_sum = 0
    score_sum = 0
    max_score = 0
    counts = {}
    for atype in THREAT_TYPES:
        counts[atype] = 0
    for alert in alerts:
        if alert.status == STATUS_ACTIVE:
            active += 1
        elif alert.status == STATUS_MITIGATED:
            mitigated += 1
        sev_sum += alert.severity
        score_sum += alert.score
        if alert.score > max_score:
            max_score = alert.score
        counts[alert.atype] = counts[alert.atype] + 1
    if total > 0:
        avg_sev = sev_sum // total
        avg_score = score_sum // total
    else:
        avg_sev = 0
        avg_score = 0
    parts = []
    for atype in THREAT_TYPES:
        parts.append(atype + ":" + str(counts[atype]))
    joined = ",".join(parts)
    return ("STATS total=%d active=%d mitigated=%d avg_sev=%d avg_score=%d "
            "max_score=%d types=%s" % (total, active, mitigated, avg_sev,
                                       avg_score, max_score, joined))
