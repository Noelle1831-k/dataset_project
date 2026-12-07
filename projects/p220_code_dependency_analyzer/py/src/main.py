"""stdin -> stdout command router for the code dependency analyzer."""

import sys

from parser import MAX_ID, MAX_LOC, parse_int, parse_kind, is_name, tokenize
from store import Store
from history import History
from mutations import (M_DUP, M_FULL, M_NOEDGE, M_NOTFOUND, M_OK,
                       delete_node, insert_node, link_nodes, unlink_nodes)
from query import find_cycle, reverse_reach
from ranking import rank
from analytics import (cycle_line, impact_line, rank_line, stats_line)

MAX_UNDO = 20000


def emit(text):
    print(text)


def read_id(text):
    value = parse_int(text)
    if value is None:
        return None, "ERR PARSE"
    if value < 1 or value > MAX_ID:
        return None, "ERR ARGS"
    return value, None


def reject_status(status, nid):
    if status == M_DUP:
        return "ERR DUP %d" % nid
    if status == M_NOTFOUND:
        return "ERR NOTFOUND %d" % nid
    if status == M_FULL:
        return "ERR FULL"
    return "ERR ARGS"


def handle_add(store, history, tokens):
    if len(tokens) != 5:
        emit("ERR PARSE")
        return
    nid, error = read_id(tokens[1])
    if error is not None:
        emit(error)
        return
    name = tokens[2]
    if not is_name(name):
        emit("ERR ARGS")
        return
    kind = parse_kind(tokens[3])
    if kind is None:
        emit("ERR KIND " + tokens[3])
        return
    raw_loc = parse_int(tokens[4])
    if raw_loc is None:
        emit("ERR PARSE")
        return
    if raw_loc < 0 or raw_loc > MAX_LOC:
        emit("ERR ARGS")
        return
    status = insert_node(store, history, nid, name, kind, raw_loc)
    if status == M_OK:
        emit("OK ADDED %d" % nid)
    else:
        emit(reject_status(status, nid))


def handle_dep(store, history, tokens, linked):
    if len(tokens) != 3:
        emit("ERR PARSE")
        return
    src, error = read_id(tokens[1])
    if error is not None:
        emit(error)
        return
    dst, error = read_id(tokens[2])
    if error is not None:
        emit(error)
        return
    if src == dst:
        emit("ERR SELF %d" % src)
        return
    if not store.has_node(src):
        emit("ERR NOTFOUND %d" % src)
        return
    if not store.has_node(dst):
        emit("ERR NOTFOUND %d" % dst)
        return
    if linked:
        status = link_nodes(store, history, src, dst)
    else:
        status = unlink_nodes(store, history, src, dst)
    if status == M_OK:
        if linked:
            emit("OK DEP %d %d" % (src, dst))
        else:
            emit("OK UNDEP %d %d" % (src, dst))
    elif status == M_NOEDGE:
        emit("ERR NOEDGE %d %d" % (src, dst))
    else:
        emit(reject_status(status, src))


def handle_del(store, history, tokens):
    if len(tokens) != 2:
        emit("ERR PARSE")
        return
    nid, error = read_id(tokens[1])
    if error is not None:
        emit(error)
        return
    status, removed = delete_node(store, history, nid)
    if status == M_OK:
        emit("OK DEL %d %d" % (nid, removed))
    else:
        emit("ERR NOTFOUND %d" % nid)


def handle_impact(store, tokens):
    if len(tokens) != 2:
        emit("ERR PARSE")
        return
    nid, error = read_id(tokens[1])
    if error is not None:
        emit(error)
        return
    if not store.has_node(nid):
        emit("ERR NOTFOUND %d" % nid)
        return
    emit(impact_line(nid, reverse_reach(store, nid)))


def handle_cycle(store, tokens):
    if len(tokens) != 1:
        emit("ERR PARSE")
        return
    emit(cycle_line(find_cycle(store)))


def handle_rank(store, tokens):
    if len(tokens) != 2 and len(tokens) != 3:
        emit("ERR PARSE")
        return
    count = parse_int(tokens[1])
    if count is None:
        emit("ERR PARSE")
        return
    if count < 1 or count > MAX_ID:
        emit("ERR ARGS")
        return
    kind = None
    if len(tokens) == 3:
        kind = parse_kind(tokens[2])
        if kind is None:
            emit("ERR KIND " + tokens[2])
            return
    pairs = rank(store, count, kind)
    emit(rank_line(count, pairs))


def handle_stats(store, tokens):
    if len(tokens) != 1:
        emit("ERR PARSE")
        return
    emit(stats_line(store))


def handle_undo(store, history, tokens):
    if len(tokens) != 2:
        emit("ERR PARSE")
        return
    count = parse_int(tokens[1])
    if count is None:
        emit("ERR PARSE")
        return
    if count < 1 or count > MAX_UNDO:
        emit("ERR ARGS")
        return
    applied = history.undo(store, count)
    emit("OK UNDO %d" % applied)


def dispatch(store, history, tokens):
    command = tokens[0]
    if command == "ADD":
        handle_add(store, history, tokens)
    elif command == "DEP":
        handle_dep(store, history, tokens, True)
    elif command == "UNDEP":
        handle_dep(store, history, tokens, False)
    elif command == "DEL":
        handle_del(store, history, tokens)
    elif command == "IMPACT":
        handle_impact(store, tokens)
    elif command == "CYCLE":
        handle_cycle(store, tokens)
    elif command == "RANK":
        handle_rank(store, tokens)
    elif command == "STATS":
        handle_stats(store, tokens)
    elif command == "UNDO":
        handle_undo(store, history, tokens)
    else:
        emit("ERR UNKNOWN " + command)


def run(stream):
    store = Store()
    history = History()
    while True:
        line = stream.readline()
        if line == "":
            break
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) != 1:
                emit("ERR PARSE")
                continue
            emit("OK BYE")
            break
        dispatch(store, history, tokens)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
