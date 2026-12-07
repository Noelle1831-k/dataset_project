def filter_matches(store, sport=None, minimum_rating=None):
    result = []
    for record in store.all():
        if sport is not None and record["sport"] != sport:
            continue
        if minimum_rating is not None and record["rating"] < minimum_rating:
            continue
        result.append(record)
    return result


def sorted_by_id(matches):
    ordered = list(matches)
    ordered.sort(key=lambda item: item["id"])
    return ordered


def list_matches(store, sport=None, minimum_rating=None):
    matches = filter_matches(store, sport, minimum_rating)
    return sorted_by_id(matches)


def count_matches(store, sport=None):
    total = 0
    for record in store.all():
        if sport is None or record["sport"] == sport:
            total += 1
    return total
