from parser import parse_int, valid_category


def score_of(store, exp):
    weight = store.prefs.get(exp.cat, 0)
    return (exp.rating * (10000 + weight)) // 10000


def recommend(store, hist, tokens):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    cat = tokens[1]
    if cat != "ALL" and not valid_category(cat):
        return ["ERR ARGS"]
    k = parse_int(tokens[2], 1, 50)
    if k is None:
        return ["ERR ARGS"]
    pairs = []
    for exp in store.exps:
        if not exp.active or exp.seats <= 0:
            continue
        if cat != "ALL" and exp.cat != cat:
            continue
        pairs.append((score_of(store, exp), exp.eid))
    if not pairs:
        return ["ERR EMPTY"]
    pairs.sort(key=lambda p: (-p[0], p[1]))
    if k < len(pairs):
        pairs = pairs[:k]
    lines = ["RCOUNT %d" % len(pairs)]
    for i, pair in enumerate(pairs):
        lines.append("RANK %d %s %d" % (i + 1, pair[1], pair[0]))
    return lines
