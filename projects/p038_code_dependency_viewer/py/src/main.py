import sys
import parser
import store
import mutations
import history
import query
import ranking
import analytics


def dispatch(st, hist, toks):
    verb = toks[0]
    if verb == "QUIT":
        return None
    if mutations.is_mutator(verb):
        before = st.clone()
        msg = mutations.apply(st, toks)
        if msg.startswith("OK "):
            hist.push_snapshot(before)
        return [msg]
    if verb == "PATH":
        if len(toks) != 3:
            return ["ERR BAD_ARGS"]
        a = toks[1]
        b = toks[2]
        if not parser.is_ident(a) or not parser.is_ident(b):
            return ["ERR BAD_ARGS"]
        if not st.has(a):
            return ["ERR NO_SUCH " + a]
        if not st.has(b):
            return ["ERR NO_SUCH " + b]
        path = query.bfs_path(st, a, b)
        if path is None:
            return ["PATH -1"]
        return ["PATH " + str(len(path) - 1) + " " + " > ".join(path)]
    if verb == "IMPACT":
        if len(toks) != 2:
            return ["ERR BAD_ARGS"]
        mid = toks[1]
        if not parser.is_ident(mid):
            return ["ERR BAD_ARGS"]
        if not st.has(mid):
            return ["ERR NO_SUCH " + mid]
        return [analytics.impact_line(st, mid)]
    if verb == "TOP":
        if len(toks) != 2:
            return ["ERR BAD_ARGS"]
        k = parser.parse_int(toks[1], 0, 1000000)
        if k is None:
            return ["ERR BAD_ARGS"]
        return ranking.format_top(ranking.top(st, k))
    if verb == "LIST":
        if len(toks) != 2:
            return ["ERR BAD_ARGS"]
        if not parser.valid_filter(toks[1]):
            return ["ERR BAD_KIND"]
        return analytics.list_lines(st, toks[1])
    if verb == "STATS":
        if len(toks) != 1:
            return ["ERR BAD_ARGS"]
        return [analytics.stats_line(st)]
    if verb == "UNDO":
        if len(toks) != 1:
            return ["ERR BAD_ARGS"]
        snap = hist.undo()
        if snap is None:
            return ["ERR NO_UNDO"]
        st.mods = snap.mods
        st.order = snap.order
        st.edges = snap.edges
        return ["OK UNDO"]
    return ["ERR BAD_VERB"]


def main():
    st = store.Store()
    hist = history.History()
    for line in sys.stdin:
        toks = parser.tokenize(line)
        if not toks:
            continue
        res = dispatch(st, hist, toks)
        if res is None:
            break
        i = 0
        while i < len(res):
            print(res[i])
            i += 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
