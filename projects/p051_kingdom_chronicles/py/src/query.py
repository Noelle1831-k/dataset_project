"""Read-only reports over the kingdom repository."""

from analytics import format_stats
from parser import err, int_in_range, keyword
from ranking import rank_lines, score_of


def format_kingdom(realm):
    return ("KINGDOM " + realm.kid
            + " score=" + str(score_of(realm))
            + " gold=" + str(realm.gold)
            + " food=" + str(realm.food)
            + " wood=" + str(realm.wood)
            + " stone=" + str(realm.stone)
            + " turn=" + str(realm.turn)
            + " terr=" + str(realm.territory)
            + " farm=" + str(realm.farms)
            + " mine=" + str(realm.mines)
            + " lumber=" + str(realm.lumberyards)
            + " barracks=" + str(realm.barracks)
            + " wall=" + str(realm.walls)
            + " inf=" + str(realm.infantry)
            + " arc=" + str(realm.archer)
            + " cav=" + str(realm.cavalry)
            + " agri=" + str(realm.agriculture)
            + " metal=" + str(realm.metallurgy)
            + " logi=" + str(realm.logistics)
            + " army=" + str(realm.army()))


def query_detail(store, kid):
    realm = store.get(kid)
    if realm is None:
        return [err("NO_KINGDOM")]
    return [format_kingdom(realm)]


def query_list(store):
    lines = ["LIST " + str(store.count())]
    for realm in store.all():
        lines.append("KING " + realm.kid + " " + str(score_of(realm))
                     + " " + str(realm.territory))
    lines.append("END " + str(store.count()))
    return lines


def query_rank(store, toks):
    if len(toks) != 3:
        return [err("BAD_SYNTAX")]
    status, limit = int_in_range(toks[2], 1, 1000)
    if status != "OK":
        return [err(status)]
    if store.count() == 0:
        return ["TOTAL 0"]
    return rank_lines(store, limit)


def dispatch_query(store, toks):
    """Route QUERY subforms; the command word itself is already consumed."""
    if len(toks) == 2:
        sub = keyword(toks[1])
        if sub == "stats":
            return [format_stats(store)]
        if sub == "list":
            return query_list(store)
        return query_detail(store, toks[1])
    if len(toks) == 3 and keyword(toks[1]) == "rank":
        return query_rank(store, toks)
    return [err("BAD_SYNTAX")]
