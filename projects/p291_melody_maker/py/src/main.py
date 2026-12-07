"""Command router and stdin -> stdout execution loop."""

import sys

try:
    from . import analytics
    from . import mutations
    from . import parser
    from . import query
    from . import ranking
    from . import store as store_mod
    from .history import History
except ImportError:
    import analytics
    import mutations
    import parser
    import query
    import ranking
    import store as store_mod
    from history import History


def dispatch(store, hist, tokens):
    """Handle one tokenized command; returns the text block to print."""
    cmd = parser.upper(tokens[0])
    argc = len(tokens)
    if cmd == "LOAD":
        if argc != 2:
            return "ERR SYNTAX"
        return mutations.mut_load(store, hist, tokens[1])
    if cmd == "ADD":
        if argc != 5:
            return "ERR SYNTAX"
        return mutations.mut_add(store, hist, tokens[1], tokens[2], tokens[3], tokens[4])
    if cmd == "SET":
        if argc != 4:
            return "ERR SYNTAX"
        return mutations.mut_set(store, hist, tokens[1], tokens[2], tokens[3])
    if cmd == "DEL":
        if argc != 2:
            return "ERR SYNTAX"
        return mutations.mut_del(store, hist, tokens[1])
    if cmd == "COPY":
        if argc != 3:
            return "ERR SYNTAX"
        return mutations.mut_copy(store, hist, tokens[1], tokens[2])
    if cmd == "UNDO":
        if argc != 1:
            return "ERR SYNTAX"
        return hist.undo(store)
    if cmd == "LIST":
        if argc != 1 and argc != 3:
            return "ERR SYNTAX"
        if argc == 1:
            code, rows = query.select(store, None, None)
        else:
            code, rows = query.select(store, tokens[1], tokens[2])
        if code is not None:
            return "ERR " + code
        return query.render(store, rows)
    if cmd == "RANK":
        if argc != 1 and argc != 2:
            return "ERR SYNTAX"
        k = 3
        if argc == 2:
            k = parser.parse_int(tokens[1])
            if k is None:
                return "ERR SYNTAX"
            if k <= 0 or k > 1000:
                return "ERR RANGE"
        ranked = ranking.rank(store, k)
        lines = ["TOPK %d" % len(ranked)]
        for place, sid, value in ranked:
            lines.append("RK %d %s %d" % (place, sid, value))
        return "\n".join(lines)
    if cmd == "STATS":
        if argc != 1:
            return "ERR SYNTAX"
        return analytics.stats(store)
    return "ERR UNKNOWN_CMD"


def main():
    store = store_mod.Store()
    hist = History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if parser.upper(tokens[0]) == "QUIT":
            break
        print(dispatch(store, hist, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
