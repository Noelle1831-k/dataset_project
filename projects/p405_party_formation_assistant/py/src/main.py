"""Command router and stdin to stdout execution loop."""

import sys

from analytics import roster_stats
from history import History
from mutations import add_character, delete_character, update_character, form_party, eval_party, undo_action
from parser import tokenize, parse_top, in_range
from query import by_class, party_ids, query_kind
from ranking import top_k
from store import Store


def format_char(prefix, ch):
    return "%s %d %s %s %d %d" % (
        prefix, ch["id"], ch["name"], ch["cls"], ch["power"], ch["synergy"]
    )


def dispatch(store, history, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        return add_character(store, history, tokens)
    if cmd == "DEL":
        return delete_character(store, history, tokens)
    if cmd == "SET":
        return update_character(store, history, tokens)
    if cmd == "FORM":
        return form_party(store, history, tokens)
    if cmd == "EVAL":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return eval_party(store)
    if cmd == "UNDO":
        return undo_action(store, history, tokens)
    if cmd == "INIT":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        store.reset()
        history.reset()
        return ["INIT OK"]
    if cmd == "QUERY":
        return run_query(store, tokens)
    if cmd == "TOP":
        return run_top(store, tokens)
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return ["STATS " + " ".join(str(v) for v in roster_stats(store.roster))]
    return ["ERR UNKNOWN"]


def run_query(store, tokens):
    kind = query_kind(tokens)
    if kind is None:
        if len(tokens) >= 2 and tokens[1] == "CLASS":
            return ["ERR CLASS"]
        return ["ERR ARGS"]
    mode, cls = kind
    if mode == "party":
        ids = party_ids(store)
        lines = ["QUERY %d" % len(ids)]
        for cid in ids:
            lines.append("P %d" % cid)
        return lines
    matches = by_class(store.roster, cls)
    lines = ["QUERY %d" % len(matches)]
    for ch in matches:
        lines.append(format_char("C", ch))
    return lines


def run_top(store, tokens):
    k = parse_top(tokens)
    if k is None:
        return ["ERR ARGS"]
    if not in_range(k, 0, 999):
        return ["ERR RANGE"]
    picked = top_k(store.roster, k)
    lines = ["TOP %d" % len(picked)]
    for ch in picked:
        lines.append(format_char("T", ch))
    return lines


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for out in dispatch(store, history, tokens):
            print(out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
