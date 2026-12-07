"""Aggregate statistics over all registered drivers."""


def do_stats(garage, tokens):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    drivers = garage["drivers"]
    runs = 0
    boost = 0
    completed = []
    for drv in drivers:
        runs += drv["runs"]
        boost += drv["boost"]
        if drv["runs"] > 0 and drv["best_total"] >= 0:
            completed.append(drv)
    completed.sort(key=lambda drv: (drv["best_total"], drv["id"]))
    total_ms = 0
    for drv in completed:
        total_ms += drv["best_total"]
    mean = 0
    median = 0
    fastest = "-"
    fastest_lap = 0
    if len(completed) > 0:
        count = len(completed)
        mean = total_ms // count
        mid = count // 2
        if count % 2 == 1:
            median = completed[mid]["best_total"]
        else:
            median = (completed[mid - 1]["best_total"] + completed[mid]["best_total"]) // 2
        fastest = completed[0]["id"]
        fastest_lap = completed[0]["best_lap"]
        for drv in completed:
            if drv["best_lap"] >= 0 and drv["best_lap"] < fastest_lap:
                fastest_lap = drv["best_lap"]
    return "STATS drivers=%d completed=%d runs=%d mean=%d median=%d fastest=%s fastest_lap=%d boost=%d" % (
        len(drivers), len(completed), runs, mean, median, fastest,
        fastest_lap, boost)
