"""Command dispatcher and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit(line):
    print(line)


def dispatch(state, hist, tokens):
    verb = parser.parse_command(tokens)
    if verb is None:
        emit("ERR %s" % parser.ERR_SYNTAX)
        return
    if verb in mutations.MUTATORS:
        snapshot = store.copy_state(state)
        err = mutations.MUTATORS[verb](state, tokens)
        if err is not None:
            emit("ERR %s" % err)
            return
        hist.push(verb, snapshot)
        if verb == "DOC":
            emit("OK DOC %s" % tokens[1])
        elif verb == "ADD":
            emit("OK ADD %s %s" % (tokens[1], tokens[2]))
        elif verb == "EDIT":
            emit("OK EDIT %s %s %s" % (tokens[1], tokens[2], tokens[3]))
        elif verb == "DEL":
            emit("OK DEL %s %s" % (tokens[1], tokens[2]))
        else:
            emit("OK LAYOUT %s %s" % (tokens[1], tokens[2]))
        return
    if verb == "PAGE":
        if len(tokens) != 2:
            emit("ERR %s" % parser.ERR_SYNTAX)
            return
        if not parser.is_valid_id(tokens[1]):
            emit("ERR %s" % parser.ERR_ID)
            return
        doc = store.find_doc(state, tokens[1])
        if doc is None:
            emit("ERR %s" % parser.ERR_NOENT)
            return
        emit(query.format_page(doc))
        return
    if verb == "RANK":
        if len(tokens) != 3:
            emit("ERR %s" % parser.ERR_SYNTAX)
            return
        if not parser.is_valid_type(tokens[1]):
            emit("ERR %s" % parser.ERR_TYPE)
            return
        limit = parser.is_plain_int(tokens[2], 1, 64)
        if limit is None:
            emit("ERR %s" % parser.ERR_ARG)
            return
        for line in ranking.format_rank(ranking.rank_docs(state, tokens[1], limit)):
            emit(line)
        return
    if verb == "STATS":
        if len(tokens) != 1:
            emit("ERR %s" % parser.ERR_SYNTAX)
            return
        emit(analytics.format_stats(analytics.summarize(state)))
        return
    if verb == "UNDO":
        if len(tokens) != 1:
            emit("ERR %s" % parser.ERR_SYNTAX)
            return
        entry = hist.undo()
        if entry is None:
            emit("ERR %s" % parser.ERR_STATE)
            return
        history.replay(state, entry[1])
        emit("UNDO %s" % entry[0])


def run():
    state = store.new_state()
    hist = history.History()
    for line in sys.stdin:
        tokens = parser.split_line(line)
        if tokens is None:
            continue
        if tokens[0] == "QUIT":
            break
        dispatch(state, hist, tokens)
    return 0


if __name__ == "__main__":
    sys.exit(run())
