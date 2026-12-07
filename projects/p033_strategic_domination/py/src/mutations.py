"""State transitions for recruitment, combat and fortification."""
from store import ATK, DEF, get_province, valid_id


def _ready(state):
    return state is not None and state.n > 0


def recruit(state, history, pid, units):
    """Train units in a friendly province using gold and manpower."""
    if not _ready(state):
        return "ERR STATE"
    if not valid_id(state, pid):
        return "ERR ID"
    province = get_province(state, pid)
    if province.owner != "P":
        return "ERR OWN"
    if units < 1:
        return "ERR ARG"
    capacity = 20 + 3 * province.value
    if province.garrison + units > capacity:
        return "ERR CAPACITY"
    gold_cost = units * 3
    manpower_cost = units * 2
    if state.gold < gold_cost:
        return "ERR GOLD"
    if state.manpower < manpower_cost:
        return "ERR MANPOWER"
    history.record(state)
    province.garrison += units
    state.gold -= gold_cost
    state.manpower -= manpower_cost
    state.turns += 1
    return "OK RECRUIT {} {} {} {}".format(pid, province.garrison, state.gold, state.manpower)


def attack(state, history, source_id, target_id, units):
    """Resolve one deterministic attack and update ownership on victory."""
    if not _ready(state):
        return "ERR STATE"
    if not valid_id(state, source_id) or not valid_id(state, target_id):
        return "ERR ID"
    if source_id == target_id:
        return "ERR SELF"
    source = get_province(state, source_id)
    target = get_province(state, target_id)
    if source.owner != "P":
        return "ERR OWN"
    if target.owner == "P":
        return "ERR TARGET"
    if units < 1 or source.garrison - units < 1:
        return "ERR TROOPS"
    history.record(state)
    attack_power = units * ATK[source.terrain] + 5 * source.value
    defense_power = target.garrison * DEF[target.terrain] + 30 * target.fort
    source.garrison -= units
    state.turns += 1
    if attack_power > defense_power:
        survivors = units - defense_power // 150
        if survivors < 1:
            survivors = 1
        target.owner = "P"
        target.garrison = survivors
        target.fort = 0
        return "ATTACK WIN {} {} {}".format(target_id, survivors, source.garrison)
    losses = attack_power // 150
    if losses < 1:
        losses = 1
    target.garrison -= losses
    if target.garrison < 1:
        target.garrison = 1
    return "ATTACK LOSS {} {} {}".format(target_id, target.garrison, source.garrison)


def fortify(state, history, pid, points):
    """Spend gold to add permanent defensive points to a province."""
    if not _ready(state):
        return "ERR STATE"
    if not valid_id(state, pid):
        return "ERR ID"
    province = get_province(state, pid)
    if province.owner != "P":
        return "ERR OWN"
    if points < 1:
        return "ERR ARG"
    if province.fort + points > 100:
        return "ERR LIMIT"
    cost = points * 5
    if state.gold < cost:
        return "ERR GOLD"
    history.record(state)
    province.fort += points
    state.gold -= cost
    state.turns += 1
    return "OK FORTIFY {} {} {}".format(pid, province.fort, state.gold)
