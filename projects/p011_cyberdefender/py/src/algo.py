"""Risk scoring, ranking and statistics algorithms."""


def base_weight(sev):
    return 10 * sev * (1 + sev) / 2


def src_counts(events):
    counts = {}
    for ev in events:
        counts[ev.src] = counts.get(ev.src, 0) + 1
    return counts


def risk_score(ev, counts):
    weight = float(base_weight(ev.sev))
    noise = (100 - ev.conf) / 10.0
    rep = ev.count * 2
    score = weight + rep + noise
    if counts.get(ev.src, 0) >= 3:
        score *= 1.05
    if score > 200.0:
        score = 200.0
    return score


def level_of(score):
    if score < 40:
        return "LOW"
    if score < 90:
        return "MOD"
    if score < 140:
        return "HIGH"
    return "CRIT"


def ranked(events, min_sev):
    counts = src_counts(events)
    rows = []
    for ev in events:
        if ev.sev < min_sev:
            continue
        rows.append((risk_score(ev, counts), ev.eid))
    rows.sort(key=lambda row: (-row[0], row[1]))
    return rows


def aggregate(events):
    if not events:
        return (0, 0.0, 0.0, 0.0, 0)
    total = 0.0
    hi = 0.0
    lo = 1e18
    counts = src_counts(events)
    for ev in events:
        s = risk_score(ev, counts)
        total += s
        if s > hi:
            hi = s
        if s < lo:
            lo = s
    avg = total / len(events)
    return (len(events), avg, hi, lo, len(counts))


def apply_batch(events, mode, src, k):
    changed = 0
    for ev in events:
        if ev.src != src:
            continue
        if mode == "rise":
            new_conf = ev.conf + k
        else:
            new_conf = ev.conf - k
        if new_conf < 0:
            new_conf = 0
        if new_conf > 100:
            new_conf = 100
        if new_conf != ev.conf:
            changed += 1
            ev.conf = new_conf
            ev.bump()
        else:
            ev.bump()
            changed += 1
    return changed
