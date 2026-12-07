def player_at(state, player_id):
    if player_id < 1 or player_id > state.count:
        return None
    return state.players[player_id - 1]


def paused_flag(state):
    if state.paused:
        return 1
    return 0


def format_status(state, history):
    player = player_at(state, state.active + 1)
    if player is None:
        return "ERR NO_PLAYER"
    return "STATUS %d %d %s %d %d %d %d" % (
        state.count,
        state.active + 1,
        player.name,
        player.remaining,
        paused_flag(state),
        state.alerts,
        history.depth(),
    )
