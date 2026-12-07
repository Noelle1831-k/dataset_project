"""SimuChem CLI: stdin -> stdout line protocol command dispatcher."""

import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import (
    is_space_line,
    tokenize,
    parse_int,
    parse_bounded,
    valid_id,
    parse_key,
    MAX_SPECIES,
    MAX_RUNS,
)
from store import Store
from mutations import register_species, simulate_run
from history import History
from query import filter_query, find_run, select_all
from ranking import top_k
from analytics import summarize, format_stats, format_run


def emit(text):
    """Write one protocol line to stdout."""
    print(text)


def handle_species(store, history, toks):
    """SPECIES <id> <atoms> <bondEnergy> <entropy> <barrier>."""
    if len(toks) != 6:
        emit("ERR BADARG")
        return
    sid = toks[1]
    if not valid_id(sid):
        emit("ERR BADARG")
        return
    atoms = parse_bounded(toks[2], 1, 999)
    bond = parse_bounded(toks[3], 0, 100000)
    entropy = parse_bounded(toks[4], 0, 10000)
    barrier = parse_bounded(toks[5], 0, 100000)
    if atoms is None or bond is None or entropy is None or barrier is None:
        emit("ERR BADARG")
        return
    if not store.can_add_species(sid):
        emit("ERR LIMIT")
        return
    previous = register_species(store, sid, atoms, bond, entropy, barrier)
    history.record_species(sid, previous)
    emit("OK SPECIES %s" % sid)


def handle_run(store, history, toks):
    """RUN <reactant> <catalyst> <tempC> <pressureKPa> <catalystFactor>."""
    if len(toks) != 6:
        emit("ERR BADARG")
        return
    rid = toks[1]
    cid = toks[2]
    if not valid_id(rid) or not valid_id(cid):
        emit("ERR BADARG")
        return
    temp = parse_bounded(toks[3], 0, 2000)
    pressure = parse_bounded(toks[4], 1, 10000)
    factor = parse_bounded(toks[5], 0, 1000)
    if temp is None or pressure is None or factor is None:
        emit("ERR BADARG")
        return
    result = simulate_run(store, rid, cid, temp, pressure, factor)
    if result == "NOENT":
        emit("ERR NOENT")
        return
    if result == "LIMIT":
        emit("ERR LIMIT")
        return
    history.record_run(result)
    emit("OK RUN %d" % result.run_id)


def handle_undo(store, history, toks):
    """UNDO the most recent successful mutation."""
    if len(toks) != 1:
        emit("ERR BADARG")
        return
    if history.depth() == 0:
        emit("ERR EMPTY")
        return
    kind = history.undo(store)
    if kind is None:
        emit("ERR EMPTY")
        return
    emit("OK UNDO %s" % kind)


def handle_show(store, toks):
    """SHOW <runId>."""
    if len(toks) != 2:
        emit("ERR BADARG")
        return
    run_id = parse_int(toks[1])
    if run_id is None:
        emit("ERR BADARG")
        return
    rec = find_run(store, run_id)
    if rec is None:
        emit("ERR NOENT")
        return
    emit(format_run(rec))


def handle_list(store, toks):
    """LIST [verdictFilter]."""
    if len(toks) > 2:
        emit("ERR BADARG")
        return
    raw = None
    if len(toks) == 2:
        raw = toks[1]
    rows, err = filter_query(store, raw)
    if err is not None:
        emit("ERR %s" % err)
        return
    emit("COUNT %d" % len(rows))
    for rec in rows:
        emit(format_run(rec))


def handle_top(store, toks):
    """TOP <k> <RATE|YIELD|ACTIVATION|DELTA>."""
    if len(toks) != 3:
        emit("ERR BADARG")
        return
    k = parse_bounded(toks[1], 1, 1000)
    key = parse_key(toks[2])
    if k is None or key is None:
        emit("ERR BADARG")
        return
    entries = top_k(store, k, key)
    emit("TOP %d" % len(entries))
    for pos, run_id, val in entries:
        emit("RANK %d %d %d" % (pos, run_id, val))


def handle_stats(store, toks):
    """STATS aggregate report."""
    if len(toks) != 1:
        emit("ERR BADARG")
        return
    stats = summarize(store)
    for line in format_stats(stats):
        emit(line)


def handle_reset(store, history, toks):
    """RESET clears runs, species and history."""
    if len(toks) != 1:
        emit("ERR BADARG")
        return
    store.reset()
    history.clear()
    emit("OK RESET")


def dispatch(store, history, line):
    """Route one protocol line. Returns False when the loop must stop."""
    toks = tokenize(line)
    if len(toks) == 0:
        return True
    cmd = toks[0].upper()
    if cmd == "QUIT" or cmd == "EXIT":
        return False
    if cmd == "SPECIES":
        handle_species(store, history, toks)
    elif cmd == "RUN":
        handle_run(store, history, toks)
    elif cmd == "UNDO":
        handle_undo(store, history, toks)
    elif cmd == "SHOW":
        handle_show(store, toks)
    elif cmd == "LIST":
        handle_list(store, toks)
    elif cmd == "TOP":
        handle_top(store, toks)
    elif cmd == "STATS":
        handle_stats(store, toks)
    elif cmd == "RESET":
        handle_reset(store, history, toks)
    else:
        emit("ERR BADARG")
    return True


def main():
    """Read protocol lines until EOF or an explicit QUIT."""
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.rstrip("\n")
        if is_space_line(line):
            continue
        if not dispatch(store, history, line):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
