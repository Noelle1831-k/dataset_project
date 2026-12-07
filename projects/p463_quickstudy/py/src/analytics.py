"""Aggregate count, rating, median and category statistics."""

import store


def stats():
    count = store.size()
    total_minutes = 0
    total_rating = 0
    for record in store.items:
        total_minutes += record["minutes"]
        total_rating += record["rating"]
    median_x2 = 0
    if count > 0:
        ordered = sorted(store.items, key=lambda record: record["minutes"])
        middle = count // 2
        if count % 2 == 1:
            median_x2 = ordered[middle]["minutes"] * 2
        else:
            median_x2 = ordered[middle - 1]["minutes"] + ordered[middle]["minutes"]
    avg_rating = 0
    if count > 0:
        avg_rating = (total_rating * 100) // count
    first = "STATS " + str(count) + "|" + str(avg_rating)
    first += "|" + str(median_x2) + "|" + str(total_minutes)
    lines = [first]
    groups = {}
    for record in store.items:
        category = record["category"]
        if category not in groups:
            groups[category] = [0, 0]
        groups[category][0] += 1
        groups[category][1] += record["rating"]
    for category in sorted(groups.keys()):
        item_count = groups[category][0]
        rating_sum = groups[category][1]
        category_avg = (rating_sum * 100) // item_count
        line = "CAT " + category + "|" + str(item_count) + "|" + str(category_avg)
        lines.append(line)
    return lines
