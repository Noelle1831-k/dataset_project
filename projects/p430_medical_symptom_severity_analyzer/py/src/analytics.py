"""Integer-only aggregate statistics and report formatting."""


def severity_median_x100(values):
    ordered = sorted(values)
    n = len(ordered)
    if n == 0:
        return 0
    if n % 2 == 1:
        return ordered[n // 2] * 100
    left = ordered[n // 2 - 1]
    right = ordered[n // 2]
    return (left + right) * 50


def compute_stats(store, sym):
    rows = store.matching(sym)
    if not rows:
        return "STATS " + sym + " count=0"
    rows.sort(key=lambda rec: (rec["day"], rec["id"]))
    count = len(rows)
    total_sev = 0
    total_dur = 0
    mild = 0
    moderate = 0
    severe = 0
    for rec in rows:
        total_sev += rec["severity"]
        total_dur += rec["duration"]
        if rec["severity"] <= 3:
            mild += 1
        elif rec["severity"] <= 6:
            moderate += 1
        else:
            severe += 1
    mean_x100 = (total_sev * 100) // count
    median_x100 = severity_median_x100([rec["severity"] for rec in rows])
    mean_dur = total_dur // count
    min_sev = rows[0]["severity"]
    max_sev = rows[0]["severity"]
    peak = rows[0]
    above7 = 0
    for rec in rows:
        sev = rec["severity"]
        if sev < min_sev:
            min_sev = sev
        if sev > max_sev:
            max_sev = sev
            peak = rec
        if sev >= 7:
            above7 += 1
    first = rows[0]
    last = rows[-1]
    delta = last["severity"] - first["severity"]
    span = last["day"] - first["day"]
    line = (
        "STATS %s count=%d mean_x100=%d median_x100=%d min=%d max=%d "
        "total_dur=%d mean_dur=%d first=%d last=%d delta=%d above7=%d "
        "mild=%d moderate=%d severe=%d peak=%d span=%d"
    )
    return line % (
        sym,
        count,
        mean_x100,
        median_x100,
        min_sev,
        max_sev,
        total_dur,
        mean_dur,
        first["day"],
        last["day"],
        delta,
        above7,
        mild,
        moderate,
        severe,
        peak["day"],
        span,
    )
