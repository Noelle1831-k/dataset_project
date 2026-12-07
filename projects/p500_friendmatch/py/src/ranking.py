"""Deterministic multi-key compatibility ranking and tie-breaking."""
from query import age_gap, common_interest_count, same_city_count


def compatibility_score(target, candidate, shared):
    score = shared * 50
    score += same_city_count(target, candidate) * 20
    gap = age_gap(target, candidate)
    if gap < 20:
        score += 20 - gap
    return score


def rank_matches(store, target, limit):
    rows = []
    for candidate in store.all_profiles():
        if candidate["id"] == target["id"]:
            continue
        shared = common_interest_count(candidate, target["interests"])
        gap = age_gap(target, candidate)
        score = compatibility_score(target, candidate, shared)
        rows.append({
            "id": candidate["id"],
            "score": score,
            "shared": shared,
            "same_city": same_city_count(target, candidate),
            "age_gap": gap,
        })
    rows.sort(key=lambda row: (-row["score"], -row["shared"], row["age_gap"], row["id"]))
    return rows[:limit]


def rank_search(rows):
    rows.sort(key=lambda row: (-row["shared"], row["age"], row["id"]))
    return rows
