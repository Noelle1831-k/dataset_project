"""Integer-only aggregates and report formatting."""

from parser import is_habitat


def median_of(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def unique_name_count(items):
    names = []
    for entity in items:
        found = False
        for existing in names:
            if existing == entity.name:
                found = True
                break
        if not found:
            names.append(entity.name)
    return len(names)


def cmd_stats(store, args):
    if len(args) != 1:
        print("ERR ARG")
        return
    habitat = args[0]
    if habitat != "ALL" and not is_habitat(habitat):
        print("ERR DOMAIN")
        return
    items = []
    for entity in store.items:
        if habitat == "ALL" or entity.habitat == habitat:
            items.append(entity)
    count = len(items)
    if count == 0:
        print("STATS 0 0 0 0 0 0 0 0")
        return
    total_rarity = 0
    total_sightings = 0
    minimum = 101
    maximum = 0
    rarities = []
    for entity in items:
        total_rarity += entity.rarity
        total_sightings += entity.count
        rarities.append(entity.rarity)
        if entity.rarity < minimum:
            minimum = entity.rarity
        if entity.rarity > maximum:
            maximum = entity.rarity
    mean = total_rarity // count
    median = median_of(rarities)
    unique = unique_name_count(items)
    print("STATS {} {} {} {} {} {} {} {}".format(
        count, total_rarity, mean, median, minimum, maximum,
        unique, total_sightings))
