"""In-memory challenge containers and indexed entity lookup."""


def make_state():
    return {"challenges": {}, "history": {}}


def make_challenge(cid, name, minp, maxp, difficulty, mode, target, budget):
    return {
        "id": cid,
        "name": name,
        "minp": minp,
        "maxp": maxp,
        "difficulty": difficulty,
        "mode": mode,
        "target": target,
        "budget": budget,
        "missions": {},
        "mission_order": [],
        "plays": {},
        "play_order": [],
    }


def put_challenge(state, challenge):
    cid = challenge["id"]
    if cid in state["challenges"]:
        raise ValueError("DUP_ID")
    state["challenges"][cid] = challenge
    state["history"][cid] = []


def find_challenge(state, cid):
    return state["challenges"].get(cid)


def require_challenge(state, cid):
    challenge = find_challenge(state, cid)
    if challenge is None:
        raise ValueError("UNKNOWN_ID")
    return challenge


def put_mission(challenge, mission):
    mid = mission["id"]
    if mid in challenge["missions"]:
        raise ValueError("DUP_MISSION")
    challenge["missions"][mid] = mission
    challenge["mission_order"].append(mid)


def put_play(challenge, play):
    pid = play["pid"]
    if pid in challenge["plays"]:
        raise ValueError("DUP_PLAYER")
    challenge["plays"][pid] = play
    challenge["play_order"].append(pid)


def remove_challenge(state, cid):
    state["challenges"].pop(cid, None)
    state["history"].pop(cid, None)


def remove_mission(challenge, mid):
    challenge["missions"].pop(mid, None)
    if mid in challenge["mission_order"]:
        challenge["mission_order"].remove(mid)


def remove_play(challenge, pid):
    challenge["plays"].pop(pid, None)
    if pid in challenge["play_order"]:
        challenge["play_order"].remove(pid)



def play_count(challenge):
    return len(challenge["play_order"])
