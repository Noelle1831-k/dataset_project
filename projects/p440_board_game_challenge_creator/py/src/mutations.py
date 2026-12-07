"""State transitions for challenges, missions, limits and playthroughs."""

import history
import store
from parser import ParseError, need_count, parse_claim_list, parse_flag, parse_id, parse_int


def create_challenge(state, tokens):
    need_count(tokens, 9)
    cid = parse_id(tokens[1])
    name = tokens[2]
    if name == "" or len(name) > 24:
        raise ParseError("BAD_ARGS")
    minp = parse_int(tokens[3], 1, 8)
    maxp = parse_int(tokens[4], 1, 8)
    if minp > maxp:
        raise ParseError("RANGE")
    difficulty = parse_int(tokens[5], 1, 5)
    mode = tokens[6]
    if mode not in ("SCORE", "MISSIONS"):
        raise ParseError("BAD_MODE")
    target = parse_int(tokens[7], 1, 1000000)
    budget = parse_int(tokens[8], 0, 1000000)
    if store.find_challenge(state, cid) is not None:
        raise ParseError("DUP_ID")
    challenge = store.make_challenge(cid, name, minp, maxp, difficulty, mode, target, budget)
    store.put_challenge(state, challenge)
    history.record(state, cid, "CREATE")
    return ["OK CREATED %s" % cid]


def add_mission(state, tokens):
    need_count(tokens, 6)
    cid = parse_id(tokens[1])
    challenge = store.find_challenge(state, cid)
    if challenge is None:
        raise ParseError("UNKNOWN_ID")
    mid = parse_id(tokens[2])
    points = parse_int(tokens[3], 0, 100000)
    cost = parse_int(tokens[4], 0, 100000)
    required = parse_flag(tokens[5])
    if mid in challenge["missions"]:
        raise ParseError("DUP_MISSION")
    if required == 1 and store.play_count(challenge) > 0:
        raise ParseError("LATE_REQUIRED")
    mission = {"id": mid, "points": points, "cost": cost, "required": required}
    store.put_mission(challenge, mission)
    history.record(state, cid, "MISSION", mid=mid)
    return ["OK MISSION %s %s" % (cid, mid)]


def set_limit(state, tokens):
    need_count(tokens, 3)
    cid = parse_id(tokens[1])
    challenge = store.find_challenge(state, cid)
    if challenge is None:
        raise ParseError("UNKNOWN_ID")
    budget = parse_int(tokens[2], 0, 1000000)
    old_budget = challenge["budget"]
    challenge["budget"] = budget
    history.record(state, cid, "LIMIT", old_budget=old_budget)
    return ["OK LIMIT %s %d" % (cid, budget)]


def add_play(state, tokens):
    need_count(tokens, 6)
    cid = parse_id(tokens[1])
    challenge = store.find_challenge(state, cid)
    if challenge is None:
        raise ParseError("UNKNOWN_ID")
    pid = parse_id(tokens[2])
    raw = parse_int(tokens[3], 0, 1000000)
    extra = parse_int(tokens[4], 0, 1000000)
    claims = parse_claim_list(tokens[5], challenge["missions"])
    if pid in challenge["plays"]:
        raise ParseError("DUP_PLAYER")
    bonus = 0
    mission_cost = 0
    for mid in claims:
        mission = challenge["missions"][mid]
        bonus += mission["points"]
        mission_cost += mission["cost"]
    total = raw + bonus
    spend = extra + mission_cost
    valid = 1
    if spend > challenge["budget"] or total < challenge["target"]:
        valid = 0
    if challenge["mode"] == "MISSIONS":
        for mid in challenge["mission_order"]:
            mission = challenge["missions"][mid]
            if mission["required"] == 1 and mid not in claims:
                valid = 0
    play = {
        "pid": pid,
        "raw": raw,
        "bonus": bonus,
        "total": total,
        "extra": extra,
        "mission_cost": mission_cost,
        "spend": spend,
        "valid": valid,
        "claims": claims,
    }
    store.put_play(challenge, play)
    history.record(state, cid, "PLAY", pid=pid)
    return ["OK PLAY %s %d %d %d" % (pid, total, spend, valid)]
