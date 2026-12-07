"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from analytics import stats_line
from history import clear_history, new_history, perform_undo, push_add, push_record
from mutations import add_player, duplicate_selection, record_result
from parser import is_game_type, is_strategy, parse_id, parse_int, parse_name, split_tokens
from query import find_players, render_matches
from ranking import rank_players, render_ranking
from store import find_player, new_store, reset_store


def do_init(tokens, store, history):
    if len(tokens) != 2:
        return (["ERR BAD_ARGS"], False)
    capacity = parse_int(tokens[1], 1, 1000)
    if capacity is None:
        return (["ERR BAD_NUM"], False)
    reset_store(store, capacity)
    clear_history(history)
    return (["OK INIT {}".format(capacity)], False)


def do_add(tokens, store, history):
    if len(tokens) != 7:
        return (["ERR BAD_ARGS"], False)
    pid = parse_id(tokens[1])
    name = parse_name(tokens[2])
    skill = parse_int(tokens[3], 0, 1000)
    form = parse_int(tokens[4], 0, 1000)
    exp = parse_int(tokens[5], 0, 1000)
    strategy = tokens[6]
    if pid is None or skill is None or form is None or exp is None:
        return (["ERR BAD_NUM"], False)
    if name is None:
        return (["ERR BAD_NAME"], False)
    if not is_strategy(strategy):
        return (["ERR BAD_TYPE"], False)
    status, code, player = add_player(store, pid, name, skill, form, exp, strategy)
    if status != "OK":
        return (["ERR {}".format(code)], False)
    push_add(history, pid)
    return (["OK ADD {} {}".format(pid, player["name"])], False)


def do_record(tokens, store, history):
    if len(tokens) != 4:
        return (["ERR BAD_ARGS"], False)
    pid = parse_id(tokens[1])
    gtype = tokens[2]
    actual = parse_int(tokens[3], 0, 1000)
    if pid is None or actual is None:
        return (["ERR BAD_NUM"], False)
    if not is_game_type(gtype):
        return (["ERR BAD_TYPE"], False)
    current = find_player(store, pid)
    before = dict(current) if current is not None else None
    status, code, detail = record_result(store, pid, gtype, actual)
    if status != "OK":
        return (["ERR {}".format(code)], False)
    push_record(history, pid, before)
    line = "OK RECORD {} {} {} bias={}".format(
        detail["pid"], actual, detail["games"], detail["bias"]
    )
    return ([line], False)


def do_predict(tokens, store, history):
    if len(tokens) < 4:
        return (["ERR BAD_ARGS"], False)
    gtype = tokens[1]
    if not is_game_type(gtype):
        return (["ERR BAD_TYPE"], False)
    count = parse_int(tokens[2], 1, 1000)
    if count is None:
        return (["ERR BAD_NUM"], False)
    raw_ids = tokens[3:]
    if len(raw_ids) != count:
        return (["ERR BAD_ARGS"], False)
    ids = []
    for text in raw_ids:
        pid = parse_id(text)
        if pid is None:
            return (["ERR BAD_NUM"], False)
        ids.append(pid)
    if duplicate_selection(ids):
        return (["ERR BAD_ARGS"], False)
    players = []
    for pid in ids:
        player = find_player(store, pid)
        if player is None:
            return (["ERR NO_PLAYER"], False)
        players.append(player)
    scored = rank_players(players, gtype, count)
    return (render_ranking(scored, gtype), False)


def do_find(tokens, store, history):
    if len(tokens) != 3:
        return (["ERR BAD_ARGS"], False)
    low = parse_int(tokens[1], 0, 1000)
    high = parse_int(tokens[2], 0, 1000)
    if low is None or high is None or low > high:
        return (["ERR BAD_NUM"], False)
    players = find_players(store, low, high)
    return (render_matches(players), False)


def dispatch(tokens, store, history):
    cmd = tokens[0]
    if cmd == "QUIT":
        return ([], True)
    if cmd == "INIT":
        return do_init(tokens, store, history)
    if not store["initialized"]:
        return (["ERR NO_INIT"], False)
    if cmd == "ADD":
        return do_add(tokens, store, history)
    elif cmd == "RECORD":
        return do_record(tokens, store, history)
    elif cmd == "PREDICT":
        return do_predict(tokens, store, history)
    elif cmd == "FIND":
        return do_find(tokens, store, history)
    elif cmd == "STATS":
        if len(tokens) != 1:
            return (["ERR BAD_ARGS"], False)
        return ([stats_line(store)], False)
    elif cmd == "UNDO":
        if len(tokens) != 1:
            return (["ERR BAD_ARGS"], False)
        status, kind, pid = perform_undo(store, history)
        if status != "OK":
            return (["ERR {}".format(kind)], False)
        return (["OK UNDO {} {}".format(kind, pid)], False)
    return (["ERR UNKNOWN_CMD"], False)


def run(stream):
    store = new_store()
    history = new_history()
    while True:
        line = stream.readline()
        if not line:
            break
        tokens = split_tokens(line)
        if not tokens:
            continue
        outputs, stop = dispatch(tokens, store, history)
        for text in outputs:
            print(text)
        if stop:
            break
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
