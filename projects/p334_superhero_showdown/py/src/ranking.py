from parser import parse_bounded


def rank_key(hero):
    return (-hero.score, -hero.wins, -hero.power, hero.id)


def ranked_heroes(store):
    heroes = store.active_heroes()
    heroes.sort(key=rank_key)
    return heroes


def top_report(store, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    limit, code = parse_bounded(tokens[2], 0, 256)
    if code:
        return "ERR " + code
    ordered = ranked_heroes(store)
    visible = ordered[:limit]
    lines = ["TOP %d" % len(visible)]
    position = 1
    for hero in visible:
        lines.append("RANK %d %s %s %d" % (
            position, hero.id, hero.name, hero.score))
        position += 1
    return "\n".join(lines)


def best_hero(store):
    ordered = ranked_heroes(store)
    if not ordered:
        return None
    return ordered[0]
