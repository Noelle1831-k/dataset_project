import query

BASE_OUTPUT = {"HAB": 0, "LAB": 2, "MINE": 2, "REACTOR": 3, "FARM": 3}
PLANET_BONUS = {
    ("MARS", "MINE"): 2,
    ("EUROPA", "LAB"): 2,
    ("TITAN", "REACTOR"): 2,
}


def structure_output(colony, item):
    base = BASE_OUTPUT[item.kind]
    bonus = PLANET_BONUS.get((colony.planet, item.kind), 0)
    return (base + bonus) * item.level


def rank_structures(colony, kind=None):
    items = query.filter_structures(colony, kind)
    items.sort(key=lambda item: (-item.level, -structure_output(colony, item), item.ident))
    return items


def top_identifier(colony, kind=None):
    ranked = rank_structures(colony, kind)
    if ranked:
        return ranked[0].ident
    return 0
