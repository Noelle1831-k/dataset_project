from parser import in_range, parse_int, valid_name, valid_player_id


def do_init(state, history, args):
    if len(args) != 4:
        return "ERR ARGS"
    count = parse_int(args[0])
    base_ms = parse_int(args[1])
    inc_ms = parse_int(args[2])
    alert_ms = parse_int(args[3])
    if count is None or base_ms is None or inc_ms is None or alert_ms is None:
        return "ERR BAD_INT"
    if not in_range(count, 1, 12) or not in_range(base_ms, 1, 86400000):
        return "ERR RANGE"
    if not in_range(inc_ms, 0, 600000) or not in_range(alert_ms, 0, base_ms):
        return "ERR RANGE"
    state.reset(count, base_ms, inc_ms, alert_ms)
    history.clear()
    return "OK INIT %d %d %d %d" % (count, base_ms, inc_ms, alert_ms)


def do_name(state, history, args):
    if len(args) != 2:
        return "ERR ARGS"
    player_id = parse_int(args[0])
    if player_id is None:
        return "ERR BAD_INT"
    if not valid_player_id(player_id, state.count):
        return "ERR NO_PLAYER"
    if not valid_name(args[1]):
        return "ERR BAD_NAME"
    history.push("NAME", state.snapshot())
    state.players[player_id - 1].name = args[1]
    return "OK NAME %d %s" % (player_id, args[1])


def do_tick(state, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    tick_ms = parse_int(args[0])
    if tick_ms is None:
        return "ERR BAD_INT"
    if not in_range(tick_ms, 0, 86400000):
        return "ERR RANGE"
    if state.paused:
        return "ERR PAUSED"
    player = state.active_player()
    if player.remaining == 0:
        return "ERR TIME_UP"
    consumed = min(tick_ms, player.remaining)
    if consumed == 0:
        return "OK TICK %d 0 %d 0" % (state.active + 1, player.remaining)
    history.push("TICK", state.snapshot())
    old_remaining = player.remaining
    player.remaining -= consumed
    player.used += consumed
    alert = 0
    if old_remaining > state.alert_ms and player.remaining <= state.alert_ms:
        state.alerts += 1
        alert = 1
    return "OK TICK %d %d %d %d" % (state.active + 1, consumed, player.remaining, alert)


def do_pause(state, history, args):
    if len(args) != 0:
        return "ERR ARGS"
    if state.paused:
        return "ERR ALREADY_PAUSED"
    history.push("PAUSE", state.snapshot())
    state.paused = True
    return "OK PAUSE"


def do_resume(state, history, args):
    if len(args) != 0:
        return "ERR ARGS"
    if not state.paused:
        return "ERR NOT_PAUSED"
    history.push("RESUME", state.snapshot())
    state.paused = False
    return "OK RESUME"


def do_next(state, history, args):
    if len(args) != 0:
        return "ERR ARGS"
    if state.paused:
        return "ERR PAUSED"
    history.push("NEXT", state.snapshot())
    outgoing = state.active
    player = state.players[outgoing]
    player.remaining += state.inc_ms
    player.turns += 1
    state.active = (outgoing + 1) % state.count
    return "OK NEXT %d %d %d" % (outgoing + 1, state.active + 1, player.remaining)
