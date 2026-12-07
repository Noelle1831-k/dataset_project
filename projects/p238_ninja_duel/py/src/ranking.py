import parser
import query
import store as st


def score(ninja):
    total = ninja.hp * 100 + ninja.stamina * 10 + ninja.atk * 5
    total += st.STANCE_SCORE[ninja.stance]
    return total


def rank_key(ninja):
    return (-score(ninja), ninja.seq)


def handle_top(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    duel = parser.parse_duel(args[0], store.duels)
    if duel is None:
        return "ERR NO_DUEL"
    k = parser.parse_int(args[1])
    if k is None:
        return "ERR ARGS"
    if k <= 0:
        return "ERR ARGS"
    pool = query.living_in_duel(store, duel)
    pool.sort(key=rank_key)
    if k < len(pool):
        pool = pool[:k]
    parts = []
    for ninja in pool:
        parts.append("%s:%d" % (ninja.nid, score(ninja)))
    head = "TOP d%d %d" % (duel, len(pool))
    if not parts:
        return head
    return head + " " + " ".join(parts)
