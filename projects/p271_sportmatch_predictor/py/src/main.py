import sys

from parser import arg_count, parse_nonneg, tokenize
from store import Store
from history import History, history_lines
from mutations import cmd_eval, cmd_fixture, cmd_predict, cmd_team
from query import cmd_query
from ranking import cmd_rank
from analytics import stats_report

ROUTES = {
    "TEAM": cmd_team,
    "FIXTURE": cmd_fixture,
    "PREDICT": cmd_predict,
    "EVAL": cmd_eval,
    "QUERY": cmd_query,
    "RANK": cmd_rank,
}


def cmd_undo(tokens, store, hist):
    if not arg_count(tokens, 0):
        return ["ERR ARG_COUNT"]
    result = hist.undo(store)
    if result is None:
        return ["ERR EMPTY_HISTORY"]
    return ["UNDO %s %s" % (result[0], result[1])]


def cmd_stats(tokens, store, hist):
    if not arg_count(tokens, 0):
        return ["ERR ARG_COUNT"]
    return [stats_report(store)]


def cmd_history(tokens, store, hist):
    if not arg_count(tokens, 1):
        return ["ERR ARG_COUNT"]
    limit = parse_nonneg(tokens[1])
    if limit is None:
        return ["ERR BAD_INT"]
    return history_lines(hist, limit)


ROUTES["UNDO"] = cmd_undo
ROUTES["STATS"] = cmd_stats
ROUTES["HISTORY"] = cmd_history


def dispatch(tokens, store, hist):
    name = tokens[0].upper()
    handler = ROUTES.get(name, None)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    return handler(tokens, store, hist)


def main():
    store = Store()
    hist = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() in ("QUIT", "END", "EXIT"):
            break
        for line in dispatch(tokens, store, hist):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
