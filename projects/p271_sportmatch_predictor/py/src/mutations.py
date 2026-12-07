from parser import arg_count, is_id, parse_nonneg
from store import make_fixture, make_team
from analytics import distribution, max3, pick_outcome, skill_score


def cmd_team(tokens, store, hist):
    if not arg_count(tokens, 7):
        return ["ERR ARG_COUNT"]
    tid = tokens[1]
    sport = tokens[2]
    if not is_id(tid) or not is_id(sport):
        return ["ERR BAD_ID"]
    nums = []
    for tok in tokens[3:8]:
        value = parse_nonneg(tok)
        if value is None:
            return ["ERR BAD_INT"]
        nums.append(value)
    fresh = make_team(sport, nums[0], nums[1], nums[2], nums[3], nums[4])
    if tid in store.teams:
        previous = store.snapshot_team(tid)
        store.teams[tid] = fresh
        hist.record("TEAM_UPDATE", tid, previous)
        return ["OK TEAM %s UPDATE" % tid]
    store.teams[tid] = fresh
    hist.record("TEAM_NEW", tid, None)
    return ["OK TEAM %s NEW" % tid]


def cmd_fixture(tokens, store, hist):
    if not arg_count(tokens, 3):
        return ["ERR ARG_COUNT"]
    fid = tokens[1]
    home = tokens[2]
    away = tokens[3]
    if not is_id(fid) or not is_id(home) or not is_id(away):
        return ["ERR BAD_ID"]
    if fid in store.fixtures:
        return ["ERR DUP_FIXTURE"]
    if home not in store.teams or away not in store.teams:
        return ["ERR NO_TEAM"]
    if home == away:
        return ["ERR SAME_TEAM"]
    if store.teams[home]["sport"] != store.teams[away]["sport"]:
        return ["ERR SPORT_MISMATCH"]
    store.seq += 1
    store.fixtures[fid] = make_fixture(home, away, store.teams[home]["sport"], store.seq)
    hist.record("FIXTURE", fid, None)
    return ["OK FIXTURE %s" % fid]


def cmd_predict(tokens, store, hist):
    if not arg_count(tokens, 1):
        return ["ERR ARG_COUNT"]
    fid = tokens[1]
    if not is_id(fid):
        return ["ERR BAD_ID"]
    if fid not in store.fixtures:
        return ["ERR NO_FIXTURE"]
    fixture = store.fixtures[fid]
    if fixture["has_pred"]:
        return ["ERR DUP_PREDICT"]
    p_home, p_draw, p_away = distribution(store, fid)
    pick = pick_outcome(p_home, p_draw, p_away)
    fixture["has_pred"] = True
    fixture["ph"] = p_home
    fixture["pd"] = p_draw
    fixture["pa"] = p_away
    fixture["pick"] = pick
    hist.record("PREDICT", fid, None)
    conf = max3(p_home, p_draw, p_away)
    return ["PREDICT %s %d %d %d %s %d" % (fid, p_home, p_draw, p_away, pick, conf)]


def cmd_eval(tokens, store, hist):
    if not arg_count(tokens, 3):
        return ["ERR ARG_COUNT"]
    fid = tokens[1]
    if not is_id(fid):
        return ["ERR BAD_ID"]
    home_score = parse_nonneg(tokens[2])
    away_score = parse_nonneg(tokens[3])
    if home_score is None or away_score is None:
        return ["ERR BAD_INT"]
    if fid not in store.fixtures:
        return ["ERR NO_FIXTURE"]
    fixture = store.fixtures[fid]
    if not fixture["has_pred"]:
        return ["ERR NO_PREDICT"]
    if fixture["evaluated"]:
        return ["ERR DUP_EVAL"]
    if home_score > away_score:
        actual = "HOME"
    elif home_score == away_score:
        actual = "DRAW"
    else:
        actual = "AWAY"
    skill = skill_score(fixture["ph"], fixture["pd"], fixture["pa"], actual)
    fixture["evaluated"] = True
    fixture["actual"] = actual
    fixture["skill"] = skill
    hist.record("EVAL", fid, None)
    correct = 1 if fixture["pick"] == actual else 0
    return ["EVAL %s %s %d %d" % (fid, actual, correct, skill)]
