"""Predicate filtering and ordered catalog scans."""

import analytics


def matches_tier(skill, wanted):
    """Apply the special ALL selector or an exact tier comparison."""
    if wanted == "ALL":
        return True
    return analytics.tier_for(analytics.difficulty(skill)) == wanted


def query_tier(store, wanted):
    """Collect matching records in ascending identifier order."""
    found = []
    for skill in store.values():
        if not matches_tier(skill, wanted):
            continue
        found.append(skill)
    found.sort(key=lambda item: item.skill_id)
    return found


def query_range(store, low, high):
    """Return records whose difficulty lies inside an inclusive band."""
    found = []
    for skill in store.values():
        score = analytics.difficulty(skill)
        if score >= low and score <= high:
            found.append(skill)
    found.sort(key=lambda item: (item.skill_id, item.name))
    return found
