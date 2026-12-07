from query import matches_filters

def score(road):
    return road["quality"] * 100 + (10 - road["traffic"]) * 50

def order_key(road):
    return (-score(road), road["distance"], road["id"])

def select_candidates(store, min_quality, max_traffic):
    selected = []
    for road in store.all():
        if matches_filters(road, min_quality, max_traffic):
            selected.append(road)
    return selected

def rank_roads(store, limit, min_quality, max_traffic):
    candidates = select_candidates(store, min_quality, max_traffic)
    if not candidates:
        return []
    candidates.sort(key=order_key)
    ranked = []
    for number, road in enumerate(candidates[:limit]):
        ranked.append((number + 1, road, score(road)))
    return ranked
