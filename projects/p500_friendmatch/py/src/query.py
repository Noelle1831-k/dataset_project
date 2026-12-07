"""Filtering and shared-interest collection for search queries."""


def common_interest_count(profile, tags):
    count = 0
    for tag in tags:
        if tag in profile["interests"]:
            count += 1
    return count


def same_city_count(left, right):
    return 1 if left["city"] == right["city"] else 0


def age_gap(left, right):
    gap = left["age"] - right["age"]
    if gap < 0:
        gap = -gap
    return gap


def search_candidates(store, tags, min_age, max_age):
    results = []
    for profile in store.all_profiles():
        if profile["age"] < min_age or profile["age"] > max_age:
            continue
        shared = common_interest_count(profile, tags)
        if shared == 0:
            continue
        results.append({
            "id": profile["id"],
            "age": profile["age"],
            "city": profile["city"],
            "shared": shared,
        })
    return results


def select_range(store, low, high):
    selected = []
    for profile in store.all_profiles():
        if low <= profile["age"] <= high:
            selected.append(profile)
    return selected
