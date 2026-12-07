"""Overlap scoring, predicate filtering and multi-key ordering."""
from domain import condition_band, condition_risk

TOP_K = 5
SORT_ORDERS = ("acuity_desc", "acuity_asc", "weight_desc", "id_asc")


def score_condition(cond, query):
    """Return (score, matched) using exact basis-point overlaps."""
    matched = len([sym for sym in cond.symptoms if sym in query])
    if matched == 0:
        return 0, 0
    coverage = (matched * 10000) // cond.symptom_count()
    relevance = (matched * 10000) // len(query)
    score = (coverage * 3 + relevance * 2) // 5
    return score, matched


def rank_candidates(registry, query):
    """Score every condition and order by score, acuity, weight, id."""
    scored = []
    for cond in registry.values():
        score, matched = score_condition(cond, query)
        if matched == 0:
            continue
        scored.append((score, matched, cond))
    scored.sort(key=lambda row: (-row[0], -row[2].acuity, -row[2].weight, row[2].cid))
    return scored


def analyze(registry, query):
    """Render the diagnosis shortlist plus its summary line."""
    scored = rank_candidates(registry, query)
    lines = []
    best = "NONE"
    total = 0
    for score, matched, cond in scored:
        total += score
        if len(lines) < TOP_K:
            lines.append(
                "DIAG %s %s score=%d matched=%d acuity=%d weight=%d band=%s"
                % (cond.cid, cond.name, score, matched, cond.acuity,
                   cond.weight, condition_band(cond))
            )
        if best == "NONE":
            best = cond.cid
    count = len(scored)
    mean = total // count if count else 0
    lines.append("SUMMARY candidates=%d best=%s mean_score=%d" % (count, best, mean))
    return lines


def filter_conditions(registry, low, high, symptom, order):
    """Inclusive acuity range scan with a symptom predicate and stable sort."""
    rows = [
        cond for cond in registry.values()
        if low <= cond.acuity <= high
        and (symptom == "*" or cond.has_symptom(symptom))
    ]
    if order == "acuity_desc":
        rows.sort(key=lambda c: (-c.acuity, -c.weight, c.cid))
    elif order == "acuity_asc":
        rows.sort(key=lambda c: (c.acuity, -c.weight, c.cid))
    elif order == "weight_desc":
        rows.sort(key=lambda c: (-c.weight, -c.acuity, c.cid))
    else:
        rows.sort(key=lambda c: c.cid)
    lines = [
        "FILTER count=%d lo=%d hi=%d sym=%s order=%s"
        % (len(rows), low, high, symptom, order)
    ]
    for cond in rows:
        lines.append(
            "ROW %s %s acuity=%d weight=%d syms=%d risk=%d"
            % (cond.cid, cond.name, cond.acuity, cond.weight,
               cond.symptom_count(), condition_risk(cond))
        )
    return lines
