from history import record_add, record_update, record_delete

def add_road(store, history, road_id, a, b, distance, traffic, quality):
    if a == b:
        return "DOMAIN"
    if store.get(road_id) is not None:
        return "DUPLICATE"
    if store.count() >= 2000:
        return "LIMIT"
    road = {"id": road_id, "a": a, "b": b, "distance": distance,
            "traffic": traffic, "quality": quality}
    store.put(road)
    record_add(history, road)
    return None

def update_road(store, history, road_id, distance, traffic, quality):
    road = store.get(road_id)
    if road is None:
        return "NOT_FOUND"
    old = dict(road)
    road["distance"] = distance
    road["traffic"] = traffic
    road["quality"] = quality
    record_update(history, old)
    return None

def delete_road(store, history, road_id):
    road = store.get(road_id)
    if road is None:
        return "NOT_FOUND"
    store.remove(road_id)
    record_delete(history, road)
    return None
