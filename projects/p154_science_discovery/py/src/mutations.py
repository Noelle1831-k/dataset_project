"""State transitions for experiments and trials, with history recording."""

from store import MAX_EXP, MAX_TRIALS, STATE_CODES
from parser import parse_positive, parse_nonneg, valid_field


def do_add_exp(store, hist, parts):
    if len(parts) != 5:
        return ["ERR BAD_ARG"]
    eid = parse_positive(parts[1])
    if eid is None:
        return ["ERR BAD_ARG"]
    if not valid_field(parts[2]):
        return ["ERR BAD_ARG"]
    budget = parse_nonneg(parts[3])
    difficulty = parse_positive(parts[4])
    if budget is None or difficulty is None:
        return ["ERR BAD_ARG"]
    if budget > 1000000000 or difficulty < 1 or difficulty > 10:
        return ["ERR RANGE"]
    if eid in store.exp_by_id:
        return ["ERR DUP_ID"]
    if len(store.exps) >= MAX_EXP:
        return ["ERR CAPACITY"]
    err = store.add_exp(eid, parts[2], budget, difficulty)
    if err is not None:
        return ["ERR " + err]
    hist.push({"kind": "EXP", "eid": eid})
    return ["OK EXP %d" % eid]


def do_add_trial(store, hist, parts):
    if len(parts) != 5:
        return ["ERR BAD_ARG"]
    eid = parse_positive(parts[1])
    tid = parse_positive(parts[2])
    if eid is None or tid is None:
        return ["ERR BAD_ARG"]
    cost = parse_nonneg(parts[3])
    score = parse_nonneg(parts[4])
    if cost is None or score is None:
        return ["ERR BAD_ARG"]
    if score > 10000:
        return ["ERR RANGE"]
    if eid not in store.exp_by_id:
        return ["ERR NO_EXP"]
    if tid in store.trial_by_id:
        return ["ERR DUP_ID"]
    if len(store.trials) >= MAX_TRIALS:
        return ["ERR CAPACITY"]
    exp = store.exp_by_id[eid]
    if exp.state != STATE_CODES["OPEN"]:
        return ["ERR STATE"]
    if exp.spent + cost > exp.budget:
        return ["ERR OVER_BUDGET"]
    err = store.add_trial(tid, eid, cost, score)
    if err is not None:
        return ["ERR " + err]
    hist.push({"kind": "TRIAL", "tid": tid})
    remain = exp.budget - exp.spent
    return ["OK TRIAL %d EXP %d REMAIN %d" % (tid, eid, remain)]


def do_set_state(store, hist, parts):
    if len(parts) != 3:
        return ["ERR BAD_ARG"]
    eid = parse_positive(parts[1])
    if eid is None:
        return ["ERR BAD_ARG"]
    exp = store.exp_by_id.get(eid)
    if exp is None:
        return ["ERR NO_EXP"]
    want = STATE_CODES.get(parts[2])
    if want is None:
        return ["ERR BAD_ARG"]
    if exp.state == want:
        return ["OK STATE %d %s" % (eid, parts[2])]
    if exp.state == STATE_CODES["ARCHIVED"]:
        return ["ERR STATE"]
    if want == STATE_CODES["ARCHIVED"] and exp.state == STATE_CODES["OPEN"]:
        return ["ERR STATE"]
    prev = exp.state
    exp.state = want
    hist.push({"kind": "STATE", "eid": eid, "prev": prev})
    return ["OK STATE %d %s" % (eid, parts[2])]


def do_reset(store, hist):
    store.reset()
    hist.clear()
    return ["OK RESET"]
