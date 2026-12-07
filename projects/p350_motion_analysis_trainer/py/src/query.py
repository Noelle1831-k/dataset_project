"""Range scans, sport filtering and deterministic listing output."""


def scan_range(store, sport, lo, hi):
    hits = []
    for rec in store.by_sport(sport):
        if rec.score >= lo and rec.score <= hi:
            hits.append(rec)
    hits.sort(key=lambda rec: (-rec.score, rec.id))
    return hits


def format_listing(hits):
    lines = ["COUNT %d" % len(hits)]
    for rec in hits:
        lines.append("REC %d %s %s %d %d" % rec.fields())
    return lines


def score_span(scores):
    if not scores:
        return (0, 0)
    low = scores[0]
    high = scores[0]
    for value in scores:
        if value < low:
            low = value
        if value > high:
            high = value
    return (low, high)


def collect_scores(records):
    scores = []
    for rec in records:
        scores.append(rec.score)
    return scores
