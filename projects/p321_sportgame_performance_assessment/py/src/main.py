"""Command router and the stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod


def handle_score(state, toks):
    if len(toks) != 2:
        return "ERR ARG_COUNT"
    rid = parser.parse_id(toks[1])
    if rid is None:
        return "ERR BAD_ARG"
    rec = state.find_record(rid)
    if rec is None:
        return "ERR NO_RECORD"
    score = analytics.score_of(rec.goals, rec.assists, rec.minutes, rec.shots)
    return "SCORE %d %s %d %d" % (
        rid,
        analytics.tier_of(score),
        analytics.bonus_of(rec.goals, rec.shots),
        analytics.penalty_of(rec.minutes),
    )


def handle_top(state, toks):
    if len(toks) != 3:
        return "ERR ARG_COUNT"
    min_total = parser.parse_int(toks[1])
    if min_total is None:
        return "ERR BAD_ARG"
    if min_total < 0 or min_total > 10000000:
        return "ERR RANGE"
    limit = parser.parse_int(toks[2])
    if limit is None:
        return "ERR BAD_ARG"
    if limit < 1 or limit > 1000:
        return "ERR RANGE"
    return ranking.format_top(ranking.top_rows(state, min_total, limit))


def handle_stats(state, toks):
    if len(toks) != 1:
        return "ERR ARG_COUNT"
    records = query.records_of_sport(state)
    agg = analytics.stats_of(records)
    athletes = len(state.athletes_of_sport(state.sport))
    return analytics.format_stats(athletes, agg)


def handle(state, line):
    """Route one raw line; returns None when the session should stop."""
    toks = parser.tokenize(line)
    if len(toks) == 0:
        return ""
    verb = parser.command_of(toks)
    if verb == "QUIT":
        return None
    if verb == "INIT":
        return mutations.init_session(state, toks)
    if not state.initialized:
        return "ERR NO_INIT"
    if verb == "ADD":
        return mutations.add_athlete(state, toks)
    if verb == "RECORD":
        return mutations.add_record(state, toks)
    if verb == "EDIT":
        return mutations.edit_record(state, toks)
    if verb == "DEL":
        return mutations.delete_record(state, toks)
    if verb == "UNDO":
        if len(toks) != 1:
            return "ERR ARG_COUNT"
        return history.undo(state)
    if verb == "SCORE":
        return handle_score(state, toks)
    if verb == "TOP":
        return handle_top(state, toks)
    if verb == "STATS":
        return handle_stats(state, toks)
    return "ERR UNKNOWN"


def run():
    state = store_mod.Store()
    for raw in sys.stdin:
        text = raw.strip()
        if len(text) == 0:
            continue
        result = handle(state, text)
        if result is None:
            break
        print(result)
    return 0


if __name__ == "__main__":
    sys.exit(run())
