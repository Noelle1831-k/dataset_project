"""Predicate filtering, ranking, and deterministic top-K selection."""
from domain import compatibility


def rank_matches(registry, pid, limit):
    """Rank other active profiles by score, shared interests, then id."""
    subject = registry.get(pid)
    candidates = registry.all_active()
    ranked = []
    for other in candidates:
        if other.pid == pid or subject is None:
            continue
        score, shared = compatibility(subject, other)
        ranked.append((score, shared, other.pid))
    ranked.sort(key=lambda row: (-row[0], -row[1], row[2]))
    return ranked[:limit]


def filter_profiles(registry, min_age, max_age, city, interest):
    """Select active profiles in an inclusive range and optional facets."""
    selected = []
    for profile in registry.all_active():
        if profile.age < min_age or profile.age > max_age:
            continue
        if city is not None and profile.city != city:
            continue
        if interest is not None and interest not in profile.interests:
            continue
        selected.append(profile)
    selected.sort(key=lambda item: (item.age, item.pid))
    return selected


def top_interest_counts(registry, limit=3):
    """Return (interest, count) pairs ordered by count then token."""
    counts = {}
    for profile in registry.all_active():
        for interest in profile.interests:
            counts[interest] = counts.get(interest, 0) + 1
    rows = sorted(counts.items(), key=lambda pair: (-pair[1], pair[0]))
    return rows[:limit]
