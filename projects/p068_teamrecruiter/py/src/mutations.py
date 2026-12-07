from parser import has_arity, parse_nonneg, parse_positive, token_ok
from store import MAX_POOL, Player
from history import record_action


def failure(code):
    return ["ERR " + code]


def handle_init(state, parts):
    if not has_arity(parts, 3):
        return failure("BAD_ARGS")
    budget = parse_nonneg(parts[1])
    cap = parse_positive(parts[2])
    if budget is None or cap is None:
        return failure("BAD_NUM")
    if cap > 1000:
        return failure("BAD_RANGE")
    state.reset(budget, cap)
    return ["OK"]


def handle_add(state, parts):
    if not state.initialized:
        return failure("NO_INIT")
    if not has_arity(parts, 7):
        return failure("BAD_ARGS")
    pid, name, role = parts[1], parts[2], parts[3]
    if not token_ok(pid) or not token_ok(name) or not token_ok(role):
        return failure("BAD_ARGS")
    skill = parse_nonneg(parts[4])
    potential = parse_nonneg(parts[5])
    cost = parse_nonneg(parts[6])
    if skill is None or potential is None or cost is None:
        return failure("BAD_NUM")
    if skill > potential or potential > 100:
        return failure("BAD_RANGE")
    if state.find(pid) is not None:
        return failure("DUP_ID")
    if len(state.players) >= MAX_POOL:
        return failure("POOL_FULL")
    player = Player(pid, name, role, skill, potential, cost)
    state.add_player(player)
    record_action(state, "ADD", player.copy(), state.budget, player.skill)
    return ["OK " + pid]


def handle_sign(state, parts):
    if not state.initialized:
        return failure("NO_INIT")
    if not has_arity(parts, 2):
        return failure("BAD_ARGS")
    pid = parts[1]
    player = state.find(pid)
    if player is None:
        return failure("NOT_FOUND")
    if player.signed:
        return failure("ALREADY_SIGNED")
    if state.roster_count() >= state.cap:
        return failure("CAP_FULL")
    if state.budget < player.cost:
        return failure("NO_BUDGET")
    snapshot = player.copy()
    previous_budget = state.budget
    player.signed = True
    state.budget -= player.cost
    record_action(state, "SIGN", snapshot, previous_budget, snapshot.skill)
    return ["OK " + str(state.budget) + " " + str(state.roster_count())]


def handle_release(state, parts):
    if not state.initialized:
        return failure("NO_INIT")
    if not has_arity(parts, 2):
        return failure("BAD_ARGS")
    pid = parts[1]
    player = state.find(pid)
    if player is None:
        return failure("NOT_FOUND")
    if not player.signed:
        return failure("NOT_SIGNED")
    index = state.find_index(pid)
    snapshot = player.copy()
    previous_budget = state.budget
    refund = player.cost // 2
    state.remove_at(index)
    state.budget += refund
    record_action(state, "RELEASE", snapshot, previous_budget, snapshot.skill)
    return ["OK " + str(refund) + " " + str(state.budget)]


def handle_train(state, parts):
    if not state.initialized:
        return failure("NO_INIT")
    if not has_arity(parts, 3):
        return failure("BAD_ARGS")
    pid = parts[1]
    delta = parse_positive(parts[2])
    if delta is None or delta > 10:
        return failure("BAD_NUM")
    player = state.find(pid)
    if player is None:
        return failure("NOT_FOUND")
    if not player.signed:
        return failure("NOT_SIGNED")
    if player.skill + delta > player.potential:
        return failure("BAD_RANGE")
    train_cost = delta * 3
    if state.budget < train_cost:
        return failure("NO_BUDGET")
    snapshot = player.copy()
    previous_budget = state.budget
    player.skill += delta
    state.budget -= train_cost
    record_action(state, "TRAIN", snapshot, previous_budget, snapshot.skill)
    return ["OK " + str(player.skill) + " " + str(state.budget)]
