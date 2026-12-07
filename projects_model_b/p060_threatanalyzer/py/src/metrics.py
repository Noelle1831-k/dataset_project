"""Integer statistical rollups and canonical output rendering."""
from domain import ALERT_RISK

STATUSES = ("open", "triage", "closed")

def render_threat(threat):
    return (f"THREAT id={threat.id} severity={threat.severity} confidence={threat.confidence} "
            f"risk={threat.risk()} status={threat.status} source={threat.source} category={threat.category}")

def report(registry, journal):
    rows = registry.all()
    risks = sorted(threat.risk() for threat in rows)
    total = len(risks)
    if total:
        mean, median = sum(risks) // total, risks[(total - 1) // 2]
        p90, maximum = risks[(9 * total - 1) // 10], risks[-1]
    else:
        mean = median = p90 = maximum = 0
    counts = {name: sum(1 for threat in rows if threat.status == name) for name in STATUSES}
    alerts = sum(1 for risk in risks if risk >= ALERT_RISK)
    return (f"REPORT total={total} open={counts['open']} triage={counts['triage']} "
            f"closed={counts['closed']} alerts={alerts} mean_risk={mean} median_risk={median} "
            f"p90_risk={p90} max_risk={maximum} journal={journal.count()}")

def render_rank(position, threat, score):
    return f"RANK pos={position} id={threat.id} score={score}"
