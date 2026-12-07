import query


def centre_distance(store, r, c):
    return abs(2 * r - (store.rows + 1)) + abs(2 * c - (store.cols + 1))


def rank_candidates(store, limit):
    expected = query.next_value(store)
    if expected == 0:
        return []
    following = expected + 1
    scored = []
    for r, c, value in query.candidate_cells(store):
        mobility = query.mobility(store, r, c, following)
        distance = centre_distance(store, r, c)
        scored.append((r, c, value, mobility, distance))
    scored.sort(key=lambda item: (-item[3], item[4], item[0], item[1]))
    take = min(limit, len(scored))
    result = []
    for index in range(take):
        r, c, value, mobility, distance = scored[index]
        result.append((index + 1, r, c, value, mobility))
    return result
