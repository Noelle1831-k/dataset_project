"""State transitions for scouting, training, cutting and match simulation."""

from history import begin, commit
from parser import clamp, is_name, is_role, parse_int
from ranking import attack_rating, defense_rating
from store import CAPACITY, add_athlete, find_athlete, make_athlete, remove_athlete

TRAIN_FEE = 2
MAX_UNITS = 20
MAX_SKILL = 100
REFUND_NUM = 2
REFUND_DEN = 5
REWARD_WIN = 50
REWARD_DRAW = 20
REWARD_LOSS = 5


def cmd_scout(state, args):
    if len(args) < 4 or len(args) > 5:
        return ["ERR SYNTAX"]
    aid = parse_int(args[0], 1, 9999)
    if aid is None:
        return ["ERR RANGE"]
    role = args[1]
    if not is_role(role):
        return ["ERR ROLE"]
    cost = parse_int(args[2], 0, 10000)
    skill = parse_int(args[3], 0, MAX_SKILL)
    if cost is None or skill is None:
        return ["ERR RANGE"]
    if len(args) == 5:
        name = args[4]
        if not is_name(name):
            return ["ERR SYNTAX"]
    else:
        name = "P%d" % aid
    if find_athlete(state, aid) is not None:
        return ["ERR DUP_ID"]
    if len(state["roster"]) >= CAPACITY:
        return ["ERR CAPACITY"]
    if cost > state["budget"]:
        return ["ERR BUDGET"]
    begin(state, "SCOUT", str(aid))
    state["budget"] -= cost
    add_athlete(state, make_athlete(aid, name, role, cost, skill))
    state["tick"] += 1
    commit(state)
    return ["OK SCOUT %d budget=%d" % (aid, state["budget"])]


def train_gain(skill):
    """One drill unit: diminishing returns, always at least one point."""
    return 1 + (MAX_SKILL - skill) // 25


def cmd_train(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    aid = parse_int(args[0], 1, 9999)
    if aid is None:
        return ["ERR RANGE"]
    units = parse_int(args[1], 1, MAX_UNITS)
    if units is None:
        return ["ERR RANGE"]
    athlete = find_athlete(state, aid)
    if athlete is None:
        return ["ERR NO_ID"]
    fee = units * TRAIN_FEE
    if fee > state["budget"]:
        return ["ERR BUDGET"]
    begin(state, "TRAIN", str(aid))
    state["budget"] -= fee
    done = 0
    while done < units and athlete["skill"] < MAX_SKILL:
        athlete["skill"] = clamp(athlete["skill"] + train_gain(athlete["skill"]), 0, MAX_SKILL)
        done += 1
    state["tick"] += 1
    commit(state)
    return ["OK TRAIN %d skill=%d cost=%d" % (aid, athlete["skill"], fee)]


def cmd_cut(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    aid = parse_int(args[0], 1, 9999)
    if aid is None:
        return ["ERR RANGE"]
    athlete = find_athlete(state, aid)
    if athlete is None:
        return ["ERR NO_ID"]
    refund = athlete["cost"] * REFUND_NUM // REFUND_DEN
    begin(state, "CUT", str(aid))
    remove_athlete(state, aid)
    state["budget"] += refund
    state["tick"] += 1
    commit(state)
    return ["OK CUT %d refund=%d" % (aid, refund)]


def cmd_match(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    power = parse_int(args[0], 1, 100)
    defense = parse_int(args[1], 1, 100)
    if power is None or defense is None:
        return ["ERR RANGE"]
    if len(state["roster"]) == 0:
        return ["ERR EMPTY"]
    atk = attack_rating(state)
    dfn = defense_rating(state)
    begin(state, "MATCH", "%d/%d" % (power, defense))
    state["tick"] += 1
    ours = (atk * 3) // (defense + 60)
    theirs = (power * 3) // (dfn + 60)
    if ours > theirs:
        result = "WIN"
        points = 3
        reward = REWARD_WIN
    elif ours == theirs:
        result = "DRAW"
        points = 1
        reward = REWARD_DRAW
    else:
        result = "LOSS"
        points = 0
        reward = REWARD_LOSS
    state["budget"] += reward
    state["matches"].append((state["tick"], power, defense, ours, theirs, result, points))
    for athlete in state["roster"]:
        athlete["matches"] += 1
    commit(state)
    return [
        "OK MATCH ours=%d theirs=%d result=%s points=%d budget=%d"
        % (ours, theirs, result, points, state["budget"])
    ]


HANDLERS = {
    "SCOUT": cmd_scout,
    "TRAIN": cmd_train,
    "CUT": cmd_cut,
    "MATCH": cmd_match,
}
