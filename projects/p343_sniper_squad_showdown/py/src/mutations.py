"""State transitions: mission setup, recruitment, planning and shot resolution."""

import parser
import store

ALERT_LIMIT = 12


def cmd_init(state, toks):
    """INIT <mission> <difficulty> <tickLimit> resets the world."""
    if len(toks) != 4:
        return ["ERR SYNTAX"]
    if not parser.is_mission(toks[1]):
        return ["ERR DOMAIN"]
    ok_d, diff = parser.parse_range(toks[2], 1, 5)
    ok_l, limit = parser.parse_range(toks[3], 1, 10000)
    if not ok_d or not ok_l:
        return ["ERR DOMAIN"]
    fresh = store.new_state()
    fresh["mission"] = toks[1]
    fresh["difficulty"] = diff
    fresh["tick_limit"] = limit
    fresh["status"] = "ACTIVE"
    state.clear()
    state.update(fresh)
    return ["OK INIT %s %d %d" % (toks[1], diff, limit)]


def cmd_recruit(state, toks):
    """RECRUIT <id> <skill> <rifle> <x> <y>."""
    if state["status"] == "IDLE":
        return ["ERR STATE"]
    if len(toks) != 6:
        return ["ERR SYNTAX"]
    if not parser.is_ident(toks[1]):
        return ["ERR DOMAIN"]
    if not parser.in_set(toks[3], parser.RIFLES):
        return ["ERR DOMAIN"]
    ok_s, skill = parser.parse_range(toks[2], 1, 100)
    ok_x, px = parser.parse_range(toks[4], 0, 999)
    ok_y, py = parser.parse_range(toks[5], 0, 999)
    if not ok_s or not ok_x or not ok_y:
        return ["ERR DOMAIN"]
    if store.find_sniper(state, toks[1]) is not None:
        return ["ERR DUP"]
    rec = store.make_sniper(toks[1], skill, toks[3], px, py)
    if not store.add_sniper(state, rec):
        return ["ERR LIMIT"]
    return ["OK RECRUIT %s %s" % (toks[1], toks[3])]


def cmd_target(state, toks):
    """TARGET <id> <x> <y> <value> <armor>."""
    if state["status"] == "IDLE":
        return ["ERR STATE"]
    if len(toks) != 6:
        return ["ERR SYNTAX"]
    if not parser.is_ident(toks[1]):
        return ["ERR DOMAIN"]
    ok_x, px = parser.parse_range(toks[2], 0, 999)
    ok_y, py = parser.parse_range(toks[3], 0, 999)
    ok_v, value = parser.parse_range(toks[4], 1, 10000)
    ok_a, armor = parser.parse_range(toks[5], 0, 100)
    if not ok_x or not ok_y or not ok_v or not ok_a:
        return ["ERR DOMAIN"]
    if store.find_target(state, toks[1]) is not None:
        return ["ERR DUP"]
    rec = store.make_target(toks[1], px, py, value, armor)
    if not store.add_target(state, rec):
        return ["ERR LIMIT"]
    return ["OK TARGET %s" % toks[1]]


def compute_prep(sniper, target, approach):
    """Preparation ticks for a shot, capped at nine."""
    prep = store.RIFLE_PREP[sniper["rifle"]]
    if approach == "STEALTH":
        prep += 1
    prep += distance(sniper, target) // 200
    if prep > 9:
        prep = 9
    return prep


def distance(sniper, target):
    """Manhattan distance between nest and target."""
    dx = sniper["x"] - target["x"]
    if dx < 0:
        dx = -dx
    dy = sniper["y"] - target["y"]
    if dy < 0:
        dy = -dy
    return dx + dy


def cmd_plan(state, toks):
    """PLAN <sniperId> <targetId> <approach>."""
    if state["status"] != "ACTIVE":
        return ["ERR STATE"]
    if len(toks) != 4:
        return ["ERR SYNTAX"]
    if not parser.in_set(toks[3], parser.APPROACHES):
        return ["ERR DOMAIN"]
    sniper = store.find_sniper(state, toks[1])
    target = store.find_target(state, toks[2])
    if sniper is None or target is None:
        return ["ERR NOTFOUND"]
    if target["state"] != "ACTIVE" or sniper["status"] != "READY":
        return ["ERR STATE"]
    if sniper["ammo"] <= 0:
        return ["ERR NO_AMMO"]
    prep = compute_prep(sniper, target, toks[3])
    sniper["planned"] = True
    sniper["target"] = target["id"]
    sniper["approach"] = toks[3]
    sniper["prep"] = prep
    sniper["prep0"] = prep
    return ["OK PLAN %s %s %d" % (sniper["id"], target["id"], prep)]


def resolve_shot(state, sniper, out):
    """Resolve one ready shot; emits SHOT/ALERT/STATUS lines."""
    target = store.find_target(state, sniper["target"])
    if target is None or target["state"] != "ACTIVE":
        sniper["planned"] = False
        return
    dist = distance(sniper, target)
    bonus = 12 if sniper["approach"] == "STEALTH" else -8
    acc = sniper["skill"] * 3 + store.RIFLE_ACC[sniper["rifle"]] + bonus
    acc = acc - dist // 40 - target["armor"]
    need = 120 + state["difficulty"] * 8
    sniper["ammo"] -= 1
    if acc >= need:
        points = target["value"]
        if sniper["approach"] == "STEALTH":
            points += target["value"] // 4
        if sniper["prep0"] <= 2:
            points += 50
        sniper["kills"] += 1
        sniper["score"] += points
        target["state"] = "ELIMINATED"
        sniper["planned"] = False
        out.append("SHOT %s %s HIT %d" % (sniper["id"], target["id"], points))
        return
    sniper["misses"] += 1
    sniper["planned"] = False
    out.append("SHOT %s %s MISS %d %d" % (sniper["id"], target["id"], acc, need))
    gain = 3 if sniper["approach"] == "ASSAULT" else 1
    state["alert"] += gain
    out.append("ALERT %d" % state["alert"])
    if state["alert"] >= ALERT_LIMIT:
        fail_mission(state, out)


def fail_mission(state, out):
    """Mission compromise: active targets escape and every plan is dropped."""
    state["status"] = "FAILED"
    clear_plans(state)
    for t in state["targets"]:
        if t["state"] == "ACTIVE":
            t["state"] = "ESCAPED"
    out.append("STATUS FAILED")


def clear_plans(state):
    """Drop every pending plan."""
    for s in state["snipers"]:
        s["planned"] = False
        s["target"] = ""
        s["approach"] = ""
        s["prep"] = 0
        s["prep0"] = 0


def check_mission(state, out):
    """Cleared / timeout checks evaluated after each tick."""
    if state["status"] != "ACTIVE":
        return
    if store.count_targets(state, "ACTIVE") == 0:
        state["status"] = "CLEARED"
        clear_plans(state)
        out.append("STATUS CLEARED")
        return
    if state["tick"] >= state["tick_limit"]:
        state["status"] = "TIMEOUT"
        clear_plans(state)
        for t in state["targets"]:
            if t["state"] == "ACTIVE":
                t["state"] = "ESCAPED"
        out.append("STATUS TIMEOUT")


def cmd_step(state, toks):
    """STEP <n> advances the simulation."""
    if state["status"] == "IDLE":
        return ["ERR STATE"]
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    ok_n, count = parser.parse_range(toks[1], 1, 100)
    if not ok_n:
        return ["ERR DOMAIN"]
    if state["status"] != "ACTIVE":
        return ["ERR STATE"]
    out = []
    for _ in range(count):
        if state["status"] != "ACTIVE":
            break
        state["tick"] += 1
        for s in state["snipers"]:
            if not s["planned"] or s["status"] != "READY":
                continue
            s["prep"] -= 1
            if s["prep"] > 0:
                continue
            resolve_shot(state, s, out)
        check_mission(state, out)
    out.append("OK STEP %d tick %d" % (count, state["tick"]))
    return out
