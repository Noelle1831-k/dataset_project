def rank_key(animal):
    return (-animal["score"], -animal["rarity"], animal["id"])


def rank_animals(engine, limit):
    animals = list(engine["animals"].values())
    animals.sort(key=rank_key)
    take = limit
    if take > len(animals):
        take = len(animals)
    rows = []
    index = 0
    while index < take:
        rows.append(animals[index])
        index += 1
    return rows


def best_score(engine):
    top = 0
    first = True
    for animal in engine["animals"].values():
        if first or animal["score"] > top:
            top = animal["score"]
            first = False
    return top
