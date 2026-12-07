from mutations import simulate_move


def sort_players(players):
    return sorted(players, key=lambda player: (-player.score, player.pid))


def strategy_key(plan, target):
    finish = 1 if plan["score"] >= target else 0
    return (finish, plan["score"], plan["energy"], -plan["steps"], -plan["invest"])


def choose_strategy(state, pid):
    player = state.find(pid)
    if player is None:
        return None
    best = None
    for steps in range(1, 7):
        room = player.energy - steps
        if room < 0:
            continue
        limit = min(10, room)
        for invest in range(0, limit + 1):
            plan = simulate_move(player, steps, invest)
            if plan is None:
                continue
            key = strategy_key(plan, state.target)
            if best is None or key > best["key"]:
                best = {"key": key, "plan": plan}
    if best is None:
        return {
            "steps": 0, "invest": 0, "score": player.score,
            "energy": player.energy, "code": "WAIT",
        }
    plan = best["plan"]
    if plan["score"] >= state.target:
        code = "FINISH"
    elif plan["lap"]:
        code = "LAP"
    elif plan["energy"] <= 3:
        code = "RISK"
    elif plan["gain"] >= 8:
        code = "BONUS"
    else:
        code = "BUILD"
    return {
        "steps": plan["steps"], "invest": plan["invest"],
        "score": plan["score"], "energy": plan["energy"], "code": code,
    }


def best_player(players):
    if len(players) == 0:
        return None
    return sort_players(players)[0]
