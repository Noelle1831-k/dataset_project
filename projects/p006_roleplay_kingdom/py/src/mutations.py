"""State transitions: foundation, construction, recruitment, raids and ticks."""

from parser import parse_int_code, valid_id, valid_kind
from store import Structure, ARMY_LIMIT, BASE_TAX_GOLD, BASE_HARVEST_FOOD

UNIT_GOLD = 5
UNIT_FOOD = 2
UNIT_POWER = 2
RAID_TRIBUTE = 10
RAID_PROVISION = 5
RAID_DEFENCE = 2


def do_init(state, args):
    """Reset every counter and index to the four supplied stockpiles."""
    if len(args) != 4:
        return "ERR ARGS"
    values = []
    for text in args:
        value, code = parse_int_code(text, 0, 1000000)
        if code != "":
            return code
        values.append(value)
    state.reset(values[0], values[1], values[2], values[3])
    return "OK INIT {} {} {} {}".format(values[0], values[1], values[2], values[3])


def do_build(state, args):
    """Pay for and register a structure, or reject without touching state."""
    if len(args) != 6:
        return "ERR ARGS"
    sid = args[0]
    kind = args[1]
    if not valid_id(sid):
        return "ERR BAD_ID"
    if not valid_kind(kind):
        return "ERR UNKNOWN_KIND"
    costs = []
    for index in range(2, 6):
        low = 0 if index < 5 else 1
        high = 100000 if index < 5 else 10000
        value, code = parse_int_code(args[index], low, high)
        if code != "":
            return code
        costs.append(value)
    if state.has(sid):
        return "ERR DUP_ID"
    if state.at_capacity():
        return "ERR CAPACITY"
    gold_cost, wood_cost, stone_cost, income = costs
    if state.gold < gold_cost or state.wood < wood_cost or state.stone < stone_cost:
        return "ERR INSUFFICIENT_RESOURCES"
    state.gold -= gold_cost
    state.wood -= wood_cost
    state.stone -= stone_cost
    structure = Structure(sid, kind, gold_cost, wood_cost, stone_cost, income, state.turn)
    state.insert(structure)
    score = income * 100 + structure.total_cost() * 10 - (state.turn - structure.build_turn)
    return "OK BUILD {} {} {}".format(sid, kind, score)


def do_recruit(state, args):
    """Convert treasury gold and food into standing army units."""
    if len(args) != 1:
        return "ERR ARGS"
    units, code = parse_int_code(args[0], 1, 100000)
    if code != "":
        return code
    if state.army + units > ARMY_LIMIT:
        return "ERR CAPACITY"
    gold_cost = units * UNIT_GOLD
    food_cost = units * UNIT_FOOD
    if state.gold < gold_cost or state.food < food_cost:
        return "ERR INSUFFICIENT_RESOURCES"
    state.gold -= gold_cost
    state.food -= food_cost
    state.army += units
    return "OK RECRUIT {} {}".format(units, state.army)


def do_raid(state, args):
    """Resolve one raid deterministically from attack strength vs defence."""
    if len(args) != 2:
        return "ERR ARGS"
    target, code = parse_int_code(args[0], 0, 1000000)
    if code != "":
        return code
    units, code = parse_int_code(args[1], 1, 100000)
    if code != "":
        return code
    if state.army == 0:
        return "ERR NO_ARMY"
    if units > state.army:
        return "ERR INSUFFICIENT_ARMY"
    attack = units * UNIT_POWER
    if attack >= target:
        losses = target // 4
        if losses > state.army:
            losses = state.army
        state.army -= losses
        state.gold += target * RAID_TRIBUTE
        state.food += target * RAID_PROVISION
        state.wins += 1
        state.territories += 1
        return "OK RAID WIN {} {} {} {} {}".format(
            state.gold, state.food, state.army, state.wins, state.territories)
    state.army -= units
    tribute = target * RAID_DEFENCE
    state.gold = state.gold - tribute if state.gold > tribute else 0
    return "OK RAID LOSE {} {} {} {}".format(
        state.gold, state.army, state.wins, state.territories)


def apply_income(state, structure):
    """Route one structure's output into the matching resource pool."""
    if structure.kind == "FARM":
        state.food += structure.income
    elif structure.kind == "MINE":
        state.gold += structure.income
    elif structure.kind == "LUMBER":
        state.wood += structure.income
    else:
        state.stone += structure.income


def do_tick(state, args):
    """Advance n turns, collecting taxes, income and army upkeep."""
    if len(args) != 1:
        return "ERR ARGS"
    ticks, code = parse_int_code(args[0], 1, 1000)
    if code != "":
        return code
    target_turn = state.turn + ticks
    while state.turn < target_turn:
        state.turn += 1
        state.gold += BASE_TAX_GOLD
        state.food += BASE_HARVEST_FOOD
        for sid in state.ordered_ids():
            apply_income(state, state.get(sid))
        upkeep = state.army // 2
        if state.food >= upkeep:
            state.food -= upkeep
        else:
            shortage = upkeep - state.food
            state.food = 0
            if shortage > state.army:
                shortage = state.army
            state.army -= shortage
    return "OK TICK {} {} {} {} {} {}".format(
        state.turn, state.gold, state.food, state.wood, state.stone, state.army)
