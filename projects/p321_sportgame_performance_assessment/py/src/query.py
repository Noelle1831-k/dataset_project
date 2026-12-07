"""Filtering, range scans and predicate matching over stored aggregates."""

import analytics


def athlete_summary(store, ath):
    """Aggregate one athlete: total score, total goals, record count."""
    total = 0
    goals = 0
    count = 0
    for rec in store.athlete_records(ath.ath_id):
        total += analytics.score_of(rec.goals, rec.assists, rec.minutes, rec.shots)
        goals += rec.goals
        count += 1
    return {
        "ath_id": ath.ath_id,
        "name": ath.name,
        "total": total,
        "goals": goals,
        "records": count,
    }


def candidates(store, min_total):
    """Athletes of the session sport whose summed score reaches min_total."""
    rows = []
    for ath in store.athletes_of_sport(store.sport):
        row = athlete_summary(store, ath)
        if row["total"] >= min_total:
            rows.append(row)
    return rows


def records_of_sport(store):
    """Every record whose owner belongs to the session sport."""
    picked = []
    for rid in store.order:
        rec = store.find_record(rid)
        if rec is None:
            continue
        ath = store.find_athlete(rec.ath_id)
        if ath is not None and ath.sport == store.sport:
            picked.append(rec)
    return picked


def scan_scores(store, floor_value):
    """Scores at or above a floor, used by the aggregate statistics path."""
    values = []
    for rec in records_of_sport(store):
        score = analytics.score_of(rec.goals, rec.assists, rec.minutes, rec.shots)
        if score >= floor_value:
            values.append(score)
    return values
