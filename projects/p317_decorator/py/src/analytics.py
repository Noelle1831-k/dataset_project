"""Aggregate metrics over the active decoration composition."""


def stats_summary(records, asset_count):
    count = len(records)
    total = 0
    largest = 0
    smallest = 0
    colors = set()
    for record in records:
        total += record[7]
        colors.add(record[3])
    if count == 0:
        mean = 0
        median = 0
    else:
        mean = total // count
        areas = [record[7] for record in records]
        areas.sort()
        median = areas[(count - 1) // 2]
        smallest = areas[0]
        largest = areas[-1]
    return count, asset_count, total, mean, median, smallest, largest, len(colors)


def run_stats(store):
    records = store.all_records()
    count, assets, total, mean, median, low, high, colors = stats_summary(records, len(store.assets))
    line = "STATS " + str(count) + " " + str(assets) + " " + str(total) + " " + str(mean)
    line += " " + str(median) + " " + str(low) + " " + str(high) + " " + str(colors)
    return [line]
