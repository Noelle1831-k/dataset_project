def record_action(state, action, player, previous_budget, previous_skill):
    state.history.append({
        "action": action,
        "player": player,
        "budget": previous_budget,
        "skill": previous_skill,
    })


def handle_undo(state, parts):
    if not state.initialized:
        return ["ERR NO_INIT"]
    if len(parts) != 1:
        return ["ERR BAD_ARGS"]
    if len(state.history) == 0:
        return ["ERR NO_HISTORY"]
    entry = state.history.pop()
    action = entry["action"]
    player = entry["player"]
    if action == "ADD":
        index = state.find_index(player.id)
        if index < 0:
            return ["ERR STATE_ERROR"]
        state.remove_at(index)
        state.budget = entry["budget"]
    elif action == "SIGN":
        current = state.find(player.id)
        if current is None:
            return ["ERR STATE_ERROR"]
        current.signed = False
        state.budget = entry["budget"]
    elif action == "RELEASE":
        if state.find(player.id) is not None:
            return ["ERR STATE_ERROR"]
        restored = player.copy()
        restored.signed = True
        state.add_player(restored)
        state.budget = entry["budget"]
    elif action == "TRAIN":
        current = state.find(player.id)
        if current is None:
            return ["ERR STATE_ERROR"]
        current.skill = entry["skill"]
        state.budget = entry["budget"]
    else:
        return ["ERR STATE_ERROR"]
    return ["OK " + action]
