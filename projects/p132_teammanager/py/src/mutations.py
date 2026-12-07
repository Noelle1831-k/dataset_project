"""State transitions for recruitment, training, release and match play."""

import history
import parser
import store


def cmd_init(state, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    budget = parser.parse_int(tokens[1], 0, 100000000)
    limit = parser.parse_int(tokens[2], 1, 30)
    if budget is None or limit is None:
        return ["ERR ARG"]
    fresh = store.new_state(budget, limit)
    state.clear()
    state.update(fresh)
    history.reset()
    return ["OK INIT budget=%d roster=%d" % (budget, limit)]


def cmd_sign(state, tokens):
    if len(tokens) != 5:
        return ["ERR ARG"]
    pid = tokens[1]
    role = parser.parse_role(tokens[2])
    skill = parser.parse_int(tokens[3], 1, 99)
    salary = parser.parse_int(tokens[4], 1, 100000)
    if not parser.valid_id(pid) or role is None or skill is None or salary is None:
        return ["ERR ARG"]
    if store.find_player(state, pid) is not None:
        return ["ERR DUP_ID"]
    if len(state["players"]) >= state["roster_limit"]:
        return ["ERR ROSTER_FULL"]
    cost = salary * 3
    if cost > state["budget"]:
        return ["ERR BUDGET"]
    history.push(state)
    state["budget"] -= cost
    state["players"].append(store.make_player(pid, role, skill, salary))
    return ["OK SIGN %s cost=%d budget=%d" % (pid, cost, state["budget"])]


def cmd_train(state, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    pid = tokens[1]
    delta = parser.parse_int(tokens[2], 1, 20)
    if not parser.valid_id(pid) or delta is None:
        return ["ERR ARG"]
    player = store.find_player(state, pid)
    if player is None:
        return ["ERR NO_PLAYER"]
    if player["skill"] + delta > 99:
        return ["ERR SKILL_MAX"]
    cost = delta * 250
    if cost > state["budget"]:
        return ["ERR BUDGET"]
    history.push(state)
    state["budget"] -= cost
    player["skill"] += delta
    raised = player["fatigue"] + delta * 2
    player["fatigue"] = raised if raised < 100 else 100
    return [
        "OK TRAIN %s skill=%d fatigue=%d cost=%d"
        % (pid, player["skill"], player["fatigue"], cost)
    ]


def cmd_release(state, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    pid = tokens[1]
    if not parser.valid_id(pid):
        return ["ERR ARG"]
    player = store.find_player(state, pid)
    if player is None:
        return ["ERR NO_PLAYER"]
    refund = player["salary"] // 2
    history.push(state)
    state["players"].remove(player)
    state["budget"] += refund
    return ["OK RELEASE %s refund=%d budget=%d" % (pid, refund, state["budget"])]


def cmd_match(state, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    opponent = parser.parse_int(tokens[1], 1, 100)
    if opponent is None:
        return ["ERR ARG"]
    if len(state["players"]) < 3:
        return ["ERR LINEUP"]
    power = store.team_power(state)
    foe = opponent * 10
    diff = power - foe
    if diff > 0:
        result = "win"
        gain = 4000 + diff * 5
        points = 3
        state["wins"] += 1
    elif diff == 0:
        result = "draw"
        gain = 1500
        points = 1
        state["draws"] += 1
    else:
        result = "loss"
        gain = 400
        points = 0
        state["losses"] += 1
    history.push(state)
    state["budget"] += gain
    state["points"] += points
    state["matches"] += 1
    state["tick"] += 1
    for player in state["players"]:
        raised = player["fatigue"] + 10
        player["fatigue"] = raised if raised < 100 else 100
    return [
        "OK MATCH %s power=%d foe=%d points=%d budget=%d tick=%d"
        % (result, power, foe, state["points"], state["budget"], state["tick"])
    ]


def cmd_undo(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    snapshot = history.pop()
    if snapshot is None:
        return ["ERR NO_UNDO"]
    restored = history.restore(state, snapshot)
    return [
        "OK UNDO tick=%d budget=%d players=%d"
        % (state["tick"], state["budget"], restored)
    ]
