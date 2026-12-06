"""Integer aggregate statistics and report rendering."""

MEDIUMS = ("LIT", "MUS", "ART", "FILM")


def median(values):
    n = len(values)
    if n == 0:
        return 0
    ordered = sorted(values)
    return ordered[(n - 1) // 2]


def mean(total, count):
    if count == 0:
        return 0
    return total // count


def summarize(store):
    recs = store.ordered()
    total = len(recs)
    cultures = len(store.cultures())
    score_sum = 0
    values = []
    for rec in recs:
        score_sum += rec["score"]
        values.append(rec["score"])
    best = 0
    if values:
        best = max(values)
    lines = [
        "STATS %d %d %d %d %d %d"
        % (total, cultures, score_sum, mean(score_sum, total), median(values), best)
    ]
    for code in MEDIUMS:
        group = [r for r in recs if r["medium"] == code]
        gsum = 0
        gvals = []
        for rec in group:
            gsum += rec["score"]
            gvals.append(rec["score"])
        gbest = 0
        if gvals:
            gbest = max(gvals)
        lines.append(
            "M %s %d %d %d %d %d"
            % (code, len(group), gsum, mean(gsum, len(group)), median(gvals), gbest)
        )
    return lines
