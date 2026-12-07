"""Mutating commands: INIT, ADD, ACT and TICK state transitions."""

import parser as lex
import store as arena


def record(hist, st):
    hist.push(st.snapshot())


def do_init(st, hist, toks):
    if len(toks) != 3:
        return [lex.err("ARGS")]
    ok, mode = lex.parse_mode(toks[1])
    if not ok:
        return [lex.err("MODE")]
    ok, budget = lex.parse_int(toks[2], 1, 10000)
    if not ok:
        return [lex.err("RANGE")]
    record(hist, st)
    st.reset()
    st.mode = mode
    st.budget = budget
    return ["OK INIT " + mode + " " + str(budget)]


def do_add(st, hist, toks):
    if len(toks) != 7:
        return [lex.err("ARGS")]
    ok, fid = lex.parse_id(toks[1])
    if not ok:
        return [lex.err("RANGE")]
    ok, team = lex.parse_team(toks[2])
    if not ok:
        return [lex.err("TEAM")]
    ok, hp = lex.parse_int(toks[3], 1, arena.MAX_HP)
    if not ok:
        return [lex.err("RANGE")]
    ok, atk = lex.parse_int(toks[4], 0, 999)
    if not ok:
        return [lex.err("RANGE")]
    ok, armor = lex.parse_int(toks[5], 0, 999)
    if not ok:
        return [lex.err("RANGE")]
    ok, speed = lex.parse_int(toks[6], 1, 999)
    if not ok:
        return [lex.err("RANGE")]
    if st.find(fid) is not None:
        return [lex.err("DUP_ID")]
    if len(st.fighters) >= arena.CAPACITY:
        return [lex.err("CAPACITY")]
    record(hist, st)
    st.append(arena.Fighter(fid, team, hp, atk, armor, speed))
    return ["OK ADD " + str(fid)]


def act_guard(st, hist, unit):
    if not unit.alive():
        return [lex.err("DEAD")]
    if unit.guards != 0:
        return [lex.err("ACTION")]
    record(hist, st)
    unit.guards = 1
    unit.score += 5
    return ["OK GUARD " + str(unit.id)]


def act_move(st, hist, unit, zone):
    if not unit.alive():
        return [lex.err("DEAD")]
    record(hist, st)
    if unit.zone != zone:
        unit.zone = zone
        unit.score += 20
    return ["MOVE " + str(unit.id) + " " + str(zone)]


def act_strike(st, hist, unit, target_id):
    if not unit.alive():
        return [lex.err("DEAD")]
    ok, tid = lex.parse_id(target_id)
    if not ok:
        return [lex.err("RANGE")]
    if tid == unit.id:
        return [lex.err("TARGET")]
    target = st.find(tid)
    if target is None or not target.alive():
        return [lex.err("TARGET")]
    record(hist, st)
    damage = unit.atk + unit.speed // 4 - target.armor
    if damage < 1:
        damage = 1
    if target.guards != 0:
        damage = damage // 2
        if damage < 1:
            damage = 1
        target.guards = 0
    target.hp -= damage
    if target.hp < 0:
        target.hp = 0
    st.total_dmg += damage
    unit.score += damage
    if target.hp == 0:
        unit.score += 100
        unit.elims += 1
    return ["HIT " + str(unit.id) + " " + str(target.id) + " " + str(damage) + " " + str(target.hp)]


def do_act(st, hist, toks):
    if len(toks) < 3:
        return [lex.err("ARGS")]
    ok, fid = lex.parse_id(toks[1])
    if not ok:
        return [lex.err("RANGE")]
    unit = st.find(fid)
    if unit is None:
        return [lex.err("NO_ID")]
    action = lex.upper_word(toks[2])
    if action == "GUARD":
        if len(toks) != 3:
            return [lex.err("ARGS")]
        return act_guard(st, hist, unit)
    if action == "MOVE":
        if len(toks) != 4:
            return [lex.err("ARGS")]
        ok, zone = lex.parse_int(toks[3], 1, arena.FLAG_ZONE)
        if not ok:
            return [lex.err("RANGE")]
        return act_move(st, hist, unit, zone)
    if action == "STRIKE":
        if len(toks) != 4:
            return [lex.err("ARGS")]
        return act_strike(st, hist, unit, toks[3])
    return [lex.err("ACTION")]


def do_tick(st, hist, toks):
    if len(toks) > 2:
        return [lex.err("ARGS")]
    count = 1
    if len(toks) == 2:
        ok, count = lex.parse_int(toks[1], 1, 1000)
        if not ok:
            return [lex.err("RANGE")]
    if st.tick + count > st.budget:
        return [lex.err("BUDGET")]
    record(hist, st)
    lines = []
    for _ in range(count):
        st.tick += 1
        for unit in st.fighters:
            unit.guards = 0
            if unit.alive() and unit.hp < unit.maxhp and st.tick % 3 == 0:
                unit.hp += 1
        st.flag = 0
        if st.mode == "CTF":
            holders = [u for u in st.fighters if u.alive() and u.zone == arena.FLAG_ZONE]
            if len(holders) == 1:
                team = holders[0].team
                st.flag = holders[0].id
                if team == "RED":
                    st.red_caps += 1
                else:
                    st.blue_caps += 1
                for u in st.fighters:
                    if u.alive() and u.team == team:
                        u.score += 50
        flag_txt = str(st.flag) if st.flag > 0 else "-"
        lines.append("TICK " + str(st.tick) + " " + str(st.alive_count("RED")) + " " + str(st.alive_count("BLUE")) + " " + flag_txt)
    return lines
