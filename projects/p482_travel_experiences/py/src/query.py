from parser import parse_int, valid_category


def find(store, hist, tokens):
    if len(tokens) != 5:
        return ["ERR ARGS"]
    cat = tokens[1]
    if cat != "ALL" and not valid_category(cat):
        return ["ERR ARGS"]
    max_cost = parse_int(tokens[2], 0, 100000000)
    min_rating = parse_int(tokens[3], 0, 10000)
    limit = parse_int(tokens[4], 0, 50)
    if max_cost is None or min_rating is None or limit is None:
        return ["ERR ARGS"]
    hits = []
    for exp in store.exps:
        if not exp.active:
            continue
        if cat != "ALL" and exp.cat != cat:
            continue
        if exp.cost > max_cost or exp.rating < min_rating:
            continue
        hits.append(exp)
    hits.sort(key=lambda e: (-e.rating, e.cost, e.eid))
    if limit < len(hits):
        hits = hits[:limit]
    lines = ["COUNT %d" % len(hits)]
    for exp in hits:
        lines.append(exp.line())
    return lines
