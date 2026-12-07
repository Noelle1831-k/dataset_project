def ranked_pairs(store, limit):
    pairs = []
    for name, value in store.values():
        pairs.append((name, value))
    pairs.sort(key=lambda pair: (-pair[1], pair[0]))
    return pairs[:limit]


def cmd_top(store, limit):
    pairs = ranked_pairs(store, limit)
    lines = ["TOP " + str(len(pairs))]
    position = 1
    for name, value in pairs:
        lines.append("RANK " + str(position) + " " + name + " " + str(value))
        position += 1
    return "\n".join(lines)


def top_value(store):
    pairs = ranked_pairs(store, 1)
    if not pairs:
        return 0
    return pairs[0][1]


def bottom_value(store):
    pairs = ranked_pairs(store, store.size())
    if not pairs:
        return 0
    return pairs[-1][1]


def tie_count(store):
    pairs = ranked_pairs(store, store.size())
    ties = 0
    for index in range(1, len(pairs)):
        if pairs[index][1] == pairs[index - 1][1]:
            ties += 1
    return ties
