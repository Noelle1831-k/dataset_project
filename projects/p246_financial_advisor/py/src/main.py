"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import median_score, outlier_count, stats_line, state_line
from history import record_undo
from mutations import add_client, advance, advise, delete_client
from parser import arg_count, name_ok, parse_bounds, parse_int, parse_non_negative, tokenize
from query import alloc_line, client_line, select_clients
from ranking import top_k
from store import Store


def handle_init(store, toks):
    """INIT <cash> <capacity>."""
    if not arg_count(toks, 3):
        return "ERR ARGS"
    cash = parse_non_negative(toks[1])
    cap = parse_bounds(toks[2], 1, 200)
    if cash is None or cap is None:
        return "ERR RANGE"
    store.reset(cash, cap)
    return "OK %d %d" % (cash, cap)


def handle_add(store, toks):
    """ADDCLIENT <id> <name> <risk> <capital> <goal>."""
    if not arg_count(toks, 6):
        return "ERR ARGS"
    cid = parse_int(toks[1])
    risk = parse_bounds(toks[3], 1, 5)
    capital = parse_non_negative(toks[4])
    goal = parse_non_negative(toks[5])
    if cid is None or cid <= 0 or risk is None or capital is None or goal is None:
        return "ERR RANGE"
    if not name_ok(toks[2]):
        return "ERR ARGS"
    err = add_client(store, cid, toks[2], risk, capital, goal)
    if err is not None:
        return "ERR " + err
    return "OK %d" % cid


def handle_advise(store, toks):
    """ADVISE <id> <cash_bp> <bond_bp> <equity_bp> <alt_bp>."""
    if not arg_count(toks, 6):
        return "ERR ARGS"
    cid = parse_int(toks[1])
    if cid is None or cid <= 0:
        return "ERR RANGE"
    alloc = []
    i = 2
    while i < 6:
        part = parse_non_negative(toks[i])
        if part is None or part > 10000:
            return "ERR RANGE"
        alloc.append(part)
        i += 1
    if sum(alloc) != 10000:
        return "ERR SUM"
    err = advise(store, cid, alloc)
    if err is not None:
        return "ERR " + err
    return "OK %d %d" % (cid, store.find(cid).score)


def handle_step(store, toks):
    """STEP <n> advances the deterministic tick simulation."""
    if not arg_count(toks, 2):
        return "ERR ARGS"
    n = parse_bounds(toks[1], 1, 1000)
    if n is None:
        return "ERR RANGE"
    if store.capacity == 0:
        return "ERR STATE"
    advance(store, n)
    return "OK %d %d" % (store.tick, store.wealth)


def handle_del(store, toks):
    """DELCLIENT <id>."""
    if not arg_count(toks, 2):
        return "ERR ARGS"
    cid = parse_int(toks[1])
    if cid is None or cid <= 0:
        return "ERR RANGE"
    err = delete_client(store, cid)
    if err is not None:
        return "ERR " + err
    return "OK %d" % cid


def handle_query(store, toks):
    """QUERY <id> prints a two-line client report."""
    if not arg_count(toks, 2):
        return "ERR ARGS"
    cid = parse_int(toks[1])
    if cid is None or cid <= 0:
        return "ERR RANGE"
    client = store.find(cid)
    if client is None:
        return "ERR NOTFOUND"
    return client_line(client) + "\n" + alloc_line(client)


def handle_list(store, toks):
    """LIST [risk] emits every matching active client."""
    risk = None
    if len(toks) > 1:
        if len(toks) != 2:
            return "ERR ARGS"
        risk = parse_bounds(toks[1], 1, 5)
        if risk is None:
            return "ERR RANGE"
    picked = select_clients(store, risk)
    if not picked:
        return "EMPTY"
    rows = []
    for cl in picked:
        rows.append(client_line(cl))
    return "\n".join(rows)


def handle_rank(store, toks):
    """RANK <k> lists the best plans with deterministic tie-breaking."""
    if not arg_count(toks, 2):
        return "ERR ARGS"
    k = parse_bounds(toks[1], 1, 200)
    if k is None:
        return "ERR RANGE"
    picked = top_k(store, k)
    if not picked:
        return "EMPTY"
    rows = []
    pos = 1
    for cl in picked:
        rows.append("%d %s" % (pos, client_line(cl)))
        pos += 1
    return "\n".join(rows)


def handle_stats(store, toks):
    """STATS plus a secondary MEDIAN/OUTLIER detail line."""
    if not arg_count(toks, 1):
        return "ERR ARGS"
    detail = "DETAIL %d %d" % (median_score(store), outlier_count(store))
    return stats_line(store) + "\n" + detail


def dispatch(store, line):
    """Route one raw input line to its handler result string."""
    toks = tokenize(line)
    if not toks:
        return None
    cmd = toks[0].upper()
    if cmd == "INIT":
        return handle_init(store, toks)
    if cmd == "ADDCLIENT":
        return handle_add(store, toks)
    if cmd == "ADVISE":
        return handle_advise(store, toks)
    if cmd == "STEP":
        return handle_step(store, toks)
    if cmd == "DELCLIENT":
        return handle_del(store, toks)
    if cmd == "QUERY":
        return handle_query(store, toks)
    if cmd == "LIST":
        return handle_list(store, toks)
    if cmd == "RANK":
        return handle_rank(store, toks)
    if cmd == "STATS":
        return handle_stats(store, toks)
    if cmd == "STATE":
        if not arg_count(toks, 1):
            return "ERR ARGS"
        return state_line(store)
    if cmd == "UNDO":
        if not arg_count(toks, 1):
            return "ERR ARGS"
        kind = record_undo(store)
        if kind is None:
            return "ERR EMPTY"
        return "OK UNDO " + kind
    return "ERR SYNTAX"


def main():
    """Read stdin lines until EOF or QUIT, echoing one result per command."""
    store = Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.upper() == "QUIT":
            break
        out = dispatch(store, line)
        if out is not None:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
