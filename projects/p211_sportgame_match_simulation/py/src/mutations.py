"""Match setup, squad signings and the deterministic tick simulation."""

import parser as prs
import store
import history

ACTION_BP = {
    "ATTACK": (12000, 8000, 10),
    "DEFEND": (8000, 12000, 4),
    "PRESS": (10000, 10000, 8),
    "REST": (6000, 9000, -14),
}
WEATHER_BP = {"CLEAR": 10000, "RAIN": 9200, "WIND": 9600}
VENUE_BP = {"HOME": (10600, 9400), "AWAY": (9400, 10600), "NEUTRAL": (10000, 10000)}
RNG_MOD = 2147483648
RNG_MUL = 1664525
RNG_ADD = 1013904223


def init_match(state, args):
    if len(args) != 6:
        return "INIT"
    sport = prs.upper(args[0])
    if sport not in prs.SPORTS:
        return "SPORT"
    home = args[1]
    away = args[2]
    if not prs.valid_name(home) or not prs.valid_name(away):
        return "NAME"
    if home == away:
        return "TEAM"
    venue = prs.upper(args[3])
    if not prs.contains(prs.VENUES, venue):
        return "VENUE"
    weather = prs.upper(args[4])
    if not prs.contains(prs.WEATHERS, weather):
        return "WEATHER"
    ticks = prs.parse_int(args[5], 1, 60)
    if ticks is None:
        return "TICKS"
    fresh = store.new_state()
    fresh["ready"] = True
    fresh["sport"] = sport
    fresh["home"] = home
    fresh["away"] = away
    fresh["venue"] = venue
    fresh["weather"] = weather
    fresh["total_ticks"] = ticks
    fresh["rng"] = (20261104 + len(home) * 977 + len(away) * 131 + ticks * 7) % RNG_MOD
    state.clear()
    state.update(fresh)
    return None


def sign_player(state, args):
    if not state["ready"]:
        return "NOINIT"
    if len(args) != 5:
        return "ARGS"
    side = store.team_side(state, args[0])
    if side is None:
        return "TEAM"
    name = args[1]
    if not prs.valid_name(name):
        return "NAME"
    if store.find_player(state, name) is not None:
        return "DUP"
    attack = prs.parse_int(args[2], 1, 99)
    defense = prs.parse_int(args[3], 1, 99)
    stamina = prs.parse_int(args[4], 0, 100)
    if attack is None or defense is None or stamina is None:
        return "ATTR"
    if len(store.roster(state, side)) >= prs.MAX_ROSTER:
        return "FULL"
    state["players"].append({
        "team": side,
        "name": name,
        "attack": attack,
        "defense": defense,
        "stamina": stamina,
        "points": 0,
    })
    return None


def drift_momentum(value):
    if value > 0:
        return prs.clamp(value - 3, 0, 100)
    if value < 0:
        return prs.clamp(value + 3, -100, 0)
    return 0


def drain_squad(state, side, cost):
    for player in store.roster(state, side):
        player["stamina"] = prs.clamp(player["stamina"] - cost, 0, 100)


def act_tick(state, args, stack):
    if not state["ready"]:
        return "NOINIT"
    if len(args) != 2:
        return "ARGS"
    side = store.team_side(state, args[0])
    if side is None:
        return "TEAM"
    action = prs.upper(args[1])
    if not prs.contains(prs.ACTIONS, action):
        return "ACTION"
    if state["finished"] or state["tick"] >= state["total_ticks"]:
        return "FINISHED"
    atk_bp, def_bp, cost = ACTION_BP[action]
    weather_bp = WEATHER_BP[state["weather"]]
    venue_pair = VENUE_BP[state["venue"]]
    venue_bp = venue_pair[0] if side == "HOME" else venue_pair[1]
    scaled_atk = store.team_attack(state, side) * atk_bp // 10000
    scaled_atk = scaled_atk * weather_bp // 10000
    scaled_atk = scaled_atk * venue_bp // 10000
    scaled_def = store.team_defense(state, store.opponent(side)) * def_bp // 10000
    momentum_bp = state["momentum"] * 6
    if side == "AWAY":
        momentum_bp = -momentum_bp
    chance = 4500 + (scaled_atk - scaled_def) * 12 + momentum_bp
    chance = prs.clamp(chance, 500, 9200)
    history.push(state, stack)
    state["rng"] = (state["rng"] * RNG_MUL + RNG_ADD) % RNG_MOD
    roll = state["rng"] % 10000
    state["tick"] += 1
    gained = 0
    if roll < chance:
        gained = store.sport_points(state["sport"], roll)
        state["score"][side] += gained
        scorer = store.scoring_player(state, side, state["tick"] + state["score"][side])
        if scorer is not None:
            scorer["points"] += gained
        swing = 10 if side == "HOME" else -10
        state["momentum"] = prs.clamp(state["momentum"] + swing, -100, 100)
        result = "GOAL" if state["sport"] != "BASKET" else "SCORE"
    else:
        state["momentum"] = drift_momentum(state["momentum"])
        result = "MISS"
    drain_squad(state, side, cost)
    text = "%s %s %s %d" % (store.side_name(state, side), action, result, gained)
    state["events"].append({"tick": state["tick"], "text": text})
    if state["tick"] >= state["total_ticks"]:
        state["finished"] = True
    return None
