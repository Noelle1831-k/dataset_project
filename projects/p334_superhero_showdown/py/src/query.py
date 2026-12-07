from parser import parse_bounded, valid_token


def hero_report(store, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    if not valid_token(tokens[2]):
        return "ERR ARG"
    hero = store.get(tokens[2])
    if hero is None:
        return "ERR NO_HERO"
    return "HERO %s %s %d %d %d %d %d %d %d" % (
        hero.id, hero.name, hero.power, hero.energy, hero.wins,
        hero.losses, hero.score, hero.streak, 1 if hero.active else 0)


def range_report(store, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    low, code = parse_bounded(tokens[2], 0, 9999)
    if code:
        return "ERR " + code
    high, code = parse_bounded(tokens[3], 0, 9999)
    if code:
        return "ERR " + code
    if low > high:
        return "ERR RANGE"
    matches = []
    for hero in store.active_heroes():
        if low <= hero.power <= high:
            matches.append(hero)
    matches.sort(key=lambda item: item.id)
    lines = ["RANGE %d" % len(matches)]
    for hero in matches:
        lines.append("ITEM %s %s %d %d" % (
            hero.id, hero.name, hero.power, hero.score))
    return "\n".join(lines)


def find_by_name(store, tokens):
    if len(tokens) != 3 or not valid_token(tokens[2]):
        return "ERR ARG"
    needle = tokens[2].lower()
    found = []
    for hero in store.heroes:
        if needle in hero.name.lower():
            found.append(hero)
    found.sort(key=lambda item: item.id)
    lines = ["FIND %d" % len(found)]
    for hero in found:
        lines.append("ITEM %s %s %d %d" % (
            hero.id, hero.name, hero.power, hero.score))
    return "\n".join(lines)
