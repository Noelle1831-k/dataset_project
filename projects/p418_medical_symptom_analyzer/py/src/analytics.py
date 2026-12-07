"""Aggregate counters and exact integer averages."""


def unique_symptoms(conditions):
    """Union symptom names across selected conditions."""
    seen = {}
    for condition in conditions:
        for symptom in condition.symptoms:
            seen[symptom] = True
    return seen


def top_match_condition(cases):
    """Choose the most frequent matched condition, breaking ties by id."""
    counts = {}
    for case in cases:
        for cond_id, _score in case.matches:
            counts[cond_id] = counts.get(cond_id, 0) + 1
    best_id = "-"
    best_count = 0
    for cond_id in sorted(counts):
        count = counts[cond_id]
        if count > best_count:
            best_id = cond_id
            best_count = count
    return best_id


def global_stats(store):
    """Summarize the full database on one deterministic output line."""
    conditions = list(store.conditions.values())
    count = len(conditions)
    total_severity = 0
    total_cost = 0
    for condition in conditions:
        total_severity += condition.severity
        total_cost += condition.cost
    avg_severity = total_severity // count if count else 0
    avg_cost = total_cost // count if count else 0
    symptoms = unique_symptoms(conditions)
    top_id = top_match_condition(store.cases)
    return "STATS conditions=%d symptoms=%d cases=%d avg_severity=%d avg_cost=%d top_condition=%s" % (
        count,
        len(symptoms),
        len(store.cases),
        avg_severity,
        avg_cost,
        top_id,
    )


def patient_stats(store, patient):
    """Aggregate only cases associated with one patient label."""
    cases = []
    symptoms = {}
    total_match = 0
    match_count = 0
    for case in store.cases:
        if case.patient != patient:
            continue
        cases.append(case)
        for symptom in case.symptoms:
            symptoms[symptom] = True
        for _cond_id, score in case.matches:
            total_match += score
            match_count += 1
    avg_match = total_match // match_count if match_count else 0
    top_id = top_match_condition(cases)
    return "PSTATS %s cases=%d symptoms=%d avg_match=%d top_condition=%s" % (
        patient,
        len(cases),
        len(symptoms),
        avg_match,
        top_id,
    )
