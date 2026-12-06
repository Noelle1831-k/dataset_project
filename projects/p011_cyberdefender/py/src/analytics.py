"""Integer risk scoring, severity bands and aggregate statistics."""

CAP = 20000


def base_weight(sev):
    return 5 * sev * (sev + 1)


def src_counts(events):
    counts = {}
    for ev in events:
        counts[ev.src] = counts.get(ev.src, 0) + 1
    return counts


def risk_hundredths(ev, counts):
    weight = base_weight(ev.sev)
    score = 100 * weight + 200 * ev.count + 10 * (100 - ev.conf)
    if counts.get(ev.src, 0) >= 3:
        score = (score * 21 + 10) // 20
    if score > CAP:
        score = CAP
    if score < 0:
        score = 0
    return score


def level_of(score):
    if score < 4000:
        return "LOW"
    if score < 9000:
        return "MOD"
    if score < 14000:
        return "HIGH"
    return "CRIT"


def fmt_hundredths(score):
    sign = "-" if score < 0 else ""
    score = abs(score)
    return "%s%d.%02d" % (sign, score // 100, score % 100)


def aggregate(events):
    if not events:
        return (0, 0, 0, 0, 0)
    counts = src_counts(events)
    total = 0
    high = 0
    low = -1
    for ev in events:
        score = risk_hundredths(ev, counts)
        total += score
        if score > high:
            high = score
        if low < 0 or score < low:
            low = score
    avg = (2 * total + len(events)) // (2 * len(events))
    return (len(events), avg, high, low, len(counts))
