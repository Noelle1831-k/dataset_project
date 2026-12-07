import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit(message):
    print(message)


def move_command(state, snapshots, args):
    if len(args) != 3:
        emit("ERR ARG")
        return
    pid = parser.parse_int(args[0], 1, 6)
    steps = parser.parse_int(args[1], 1, 6)
    invest = parser.parse_int(args[2], 0, 10)
    if pid is None or steps is None or invest is None:
        emit("ERR ARG")
        return
    if not state.initialized:
        emit("ERR NO_GAME")
        return
    snapshot = history.capture(state, "MOVE")
    ok, result = mutations.apply_move(state, pid, steps, invest)
    if not ok:
        emit(result)
        return
    history.push(snapshots, snapshot)
    emit("OK MOVE %d %d %d %d %d %d %d" % (
        pid, result["from"], result["to"], result["gain"],
        result["lap"], result["energy"], result["score"],
    ))


def drop_command(state, snapshots, args):
    pid = parser.parse_single(args, 1, 6)
    if pid is None:
        emit("ERR ARG")
        return
    if not state.initialized:
        emit("ERR NO_GAME")
        return
    snapshot = history.capture(state, "DROP")
    ok, result = mutations.drop_player(state, pid)
    if not ok:
        emit(result)
        return
    history.push(snapshots, snapshot)
    emit("OK DROP %d" % pid)


def strategy_command(state, args):
    pid = parser.parse_single(args, 1, 6)
    if pid is None:
        emit("ERR ARG")
        return
    if not state.initialized:
        emit("ERR NO_GAME")
        return
    tip = ranking.choose_strategy(state, pid)
    if tip is None:
        emit("ERR NO_PLAYER")
        return
    emit("TIP %d %d %d %d %d %s" % (
        pid, tip["steps"], tip["invest"], tip["score"],
        tip["energy"], tip["code"],
    ))


def print_rows(players):
    for player in players:
        emit(query.format_row(player))


def query_command(state, args):
    if not state.initialized:
        emit("ERR NO_GAME")
        return
    if len(args) == 1:
        word = args[0].upper()
        if word == "ALL":
            ordered = query.all_ranked(state)
            emit("BOARD %d %d" % (state.count(), state.target))
            print_rows(ordered)
            return
        pid = parser.parse_int(args[0], 1, 6)
        if pid is None:
            emit("ERR ARG")
            return
        player = query.find_player(state, pid)
        if player is None:
            emit("ERR NO_PLAYER")
            return
        emit("PLAYER %d %d %d %d %d %d" % (
            player.pid, player.pos, player.energy, player.score,
            player.laps, player.moves,
        ))
        return
    if len(args) == 2 and args[0].upper() == "SCORE":
        minimum = parser.parse_int(args[1], -100000, 100000)
        if minimum is None:
            emit("ERR ARG")
            return
        selected = query.score_at_least(state, minimum)
        emit("RESULT %d" % len(selected))
        print_rows(selected)
        return
    if len(args) == 2 and args[0].upper() == "TOP":
        amount = parser.parse_int(args[1], 1, 6)
        if amount is None:
            emit("ERR ARG")
            return
        selected = query.top_ranked(state, amount)
        emit("RESULT %d" % len(selected))
        print_rows(selected)
        return
    emit("ERR ARG")


def handle_line(state, snapshots, line):
    command, args = parser.parse_command(line)
    if command is None:
        return True
    if command == "QUIT":
        return False
    if command == "INIT":
        pair = parser.parse_pair(args, 1, 6, 10, 500)
        if pair is None:
            emit("ERR ARG")
            return True
        mutations.init_game(state, pair[0], pair[1])
        history.clear(snapshots)
        emit("OK INIT players=%d target=%d" % (pair[0], pair[1]))
        return True
    if command == "MOVE":
        move_command(state, snapshots, args)
        return True
    if command == "DROP":
        drop_command(state, snapshots, args)
        return True
    if command == "STRAT":
        strategy_command(state, args)
        return True
    if command == "UNDO":
        if not parser.has_no_args(args):
            emit("ERR ARG")
            return True
        if not state.initialized:
            emit("ERR NO_GAME")
            return True
        action = history.undo(snapshots, state)
        if action is None:
            emit("ERR NO_HISTORY")
        else:
            emit("OK UNDO %s" % action)
        return True
    if command == "QUERY":
        query_command(state, args)
        return True
    if command == "STATS":
        if not parser.has_no_args(args):
            emit("ERR ARG")
            return True
        if not state.initialized:
            emit("ERR NO_GAME")
            return True
        emit(analytics.format_stats(analytics.compute_stats(state)))
        return True
    emit("ERR UNKNOWN")
    return True


def main():
    state = store.GameState()
    snapshots = []
    for line in sys.stdin:
        if not handle_line(state, snapshots, line):
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
