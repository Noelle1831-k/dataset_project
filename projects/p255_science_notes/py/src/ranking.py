def compare_rank(left, right):
    if left["score"] > right["score"]:
        return -1
    if left["score"] < right["score"]:
        return 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def insert_ranked(ranked, note):
    position = 0
    while position < len(ranked):
        if compare_rank(note, ranked[position]) < 0:
            break
        position += 1
    ranked.insert(position, note)


def rank_notes(store):
    ranked = []
    for note in store["notes"].values():
        insert_ranked(ranked, note)
    return ranked


def top_notes(store, count):
    ranked = rank_notes(store)
    if count >= len(ranked):
        return ranked
    return ranked[:count]
