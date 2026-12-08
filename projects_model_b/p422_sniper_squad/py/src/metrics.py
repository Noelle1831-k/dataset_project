"""Integer-only rollups and canonical output line renderers."""


def mean_value(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def percentile(values, numerator, denominator):
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * numerator) // denominator
    return ordered[index]


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summary_line(registry):
    snipers = list(registry.snipers.values())
    skills = [s["skill"] for s in snipers]
    cleared, failed = registry.tally()
    attempts = cleared + failed
    success_pct = (cleared * 100) // attempts if attempts > 0 else 0
    elite = sum(1 for s in snipers if s["skill"] >= 80)
    return (
        f"REPORT budget={registry.budget} snipers={len(snipers)} "
        f"missions={len(registry.missions)} cleared={cleared} failed={failed} "
        f"mean_skill={mean_value(skills)} median_skill={median_value(skills)} "
        f"p90_skill={percentile(skills, 9, 10)} elite={elite} success_pct={success_pct}"
    )


def render_sniper(sniper):
    return (
        f"SNIPER id={sniper['id']} skill={sniper['skill']} "
        f"stealth={sniper['stealth']} weapon={sniper['weapon']} "
        f"status={sniper['status']} cleared={sniper['cleared']}"
    )


def render_mission(mission):
    paired = mission["sniper"] if mission["sniper"] is not None else "-"
    return (
        f"MISSION id={mission['id']} threat={mission['threat']} "
        f"difficulty={mission['difficulty']} reward={mission['reward']} "
        f"status={mission['status']} sniper={paired}"
    )
