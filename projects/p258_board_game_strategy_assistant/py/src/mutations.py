from store import BOARD_SIZE, board_energy, board_score


def init_game(state, player_count, target):
    state.reset(player_count, target)
    return state


def simulate_move(player, steps, invest):
    cost = steps + invest
    if player.energy < cost:
        return None
    raw_position = player.pos + steps
    lap = 1 if raw_position >= BOARD_SIZE else 0
    destination = raw_position % BOARD_SIZE
    gain = board_score(destination) + 2 * invest
    if lap:
        gain += 10
    energy = player.energy - cost + board_energy(destination)
    if lap:
        energy += 5
    if energy < 0:
        energy = 0
    return {
        "from": player.pos, "to": destination, "gain": gain, "lap": lap,
        "energy": energy, "score": player.score + gain, "steps": steps,
        "invest": invest,
    }


def apply_move(state, pid, steps, invest):
    player = state.find(pid)
    if player is None:
        return False, "ERR NO_PLAYER"
    plan = simulate_move(player, steps, invest)
    if plan is None:
        return False, "ERR RESOURCE"
    player.pos = plan["to"]
    player.energy = plan["energy"]
    player.score = plan["score"]
    player.laps += plan["lap"]
    player.moves += 1
    return True, plan


def drop_player(state, pid):
    if state.find(pid) is None:
        return False, "ERR NO_PLAYER"
    state.remove(pid)
    return True, {"pid": pid}


def selected_player(state, pid):
    return state.find(pid) if state.initialized else None
