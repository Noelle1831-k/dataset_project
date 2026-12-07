"""Integer-only aggregate health report."""

from parser import parse_int


def do_health(store, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    tally = store.counts()
    rows = store.active()
    total = store.size()
    total_obs = 0
    for item_id in store.ordered_ids():
        total_obs += store.items[item_id].obs
    active = len(rows)
    if active == 0:
        avg_risk = 0
        max_risk = 0
    else:
        risk_sum = 0
        max_risk = 0
        for item in rows:
            risk_sum += item.risk
            if item.risk > max_risk:
                max_risk = item.risk
        avg_risk = risk_sum // active
    health = 100 - avg_risk - 2 * tally["quarantined"]
    if health < 0:
        health = 0
    return ["OK HEALTH %d %d %d %d %d %d %d %d" % (
        total, tally["open"], tally["quarantined"], tally["removed"],
        total_obs, avg_risk, max_risk, health)]
