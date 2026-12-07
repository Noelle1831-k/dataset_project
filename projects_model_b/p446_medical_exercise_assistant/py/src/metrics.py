"""Integer statistical rollups and canonical report rendering."""

def summarize(registry, patient):
    """Compute deterministic session statistics without floating point."""
    plan = registry.get_plan(patient)
    sessions = registry.sessions_for(patient)
    if plan is None:
        return None
    if not sessions:
        return {}
    count = len(sessions)
    completion_total = 0
    adherence_total = 0
    pain_total = 0
    reps = []
    outliers = 0
    for item in sessions:
        completion = (item.reps * 10000) // plan.goal
        if completion > 10000:
            completion = 10000
        completion_total += completion
        adherence_total += item.adherence
        pain_total += item.pain * 10
        reps.append(item.reps)
        if item.reps > plan.goal * 2:
            outliers += 1
    completion = completion_total // count
    adherence = adherence_total // count
    pain_tenths = pain_total // count
    ordered = sorted(reps)
    if count % 2 == 1:
        median_reps = ordered[count // 2]
    else:
        median_reps = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    rank_index = (90 * count + 99) // 100 - 1
    if rank_index < 0:
        rank_index = 0
    p90_reps = ordered[rank_index]
    pain_quality = 100 - pain_tenths
    if pain_quality < 0:
        pain_quality = 0
    completion_pct = completion // 100
    score = (completion_pct * 55 + adherence * 35 + pain_quality * 10) // 100
    return {
        "sessions": count,
        "completion_bp": completion,
        "completion": completion // 100,
        "adherence": adherence,
        "pain_tenths": pain_tenths,
        "median_reps": median_reps,
        "p90_reps": p90_reps,
        "outliers": outliers,
        "score": score,
    }


def format_patient_report(patient, stats, alert_count):
    """Render the stable one-line patient report."""
    return ("REPORT patient=" + patient
            + " sessions=" + str(stats["sessions"])
            + " completion=" + str(stats["completion"])
            + " adherence=" + str(stats["adherence"])
            + " pain_tenths=" + str(stats["pain_tenths"])
            + " median_reps=" + str(stats["median_reps"])
            + " p90_reps=" + str(stats["p90_reps"])
            + " outliers=" + str(stats["outliers"])
            + " score=" + str(stats["score"])
            + " alerts=" + str(alert_count))


def format_rank(position, patient, stats):
    """Render one leaderboard row."""
    return ("RANK pos=" + str(position)
            + " patient=" + patient
            + " score=" + str(stats["score"])
            + " sessions=" + str(stats["sessions"])
            + " adherence=" + str(stats["adherence"]))
