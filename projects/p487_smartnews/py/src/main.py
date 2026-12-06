"""Command dispatcher and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

CHANGING = {
    "ADD": mutations.cmd_add,
    "DEL": mutations.cmd_del,
    "PREF": mutations.cmd_pref,
    "TOUCH": mutations.cmd_touch,
    "TICK": mutations.cmd_tick,
}


def handle_recommend(catalog, args):
    if len(args) != 2:
        return "ERR ARGS REC"
    user, limit_text = args
    if not parser.is_identifier(user):
        return "ERR ARG REC"
    limit = parser.parse_int(limit_text)
    if limit is None:
        return "ERR ARG REC"
    if limit < 1 or limit > 50:
        return "ERR RANGE k"
    return ranking.recommend(catalog, user, limit)


def handle_list(catalog, args):
    if len(args) != 1:
        return "ERR ARGS LIST"
    topic = args[0]
    if not parser.is_identifier(topic):
        return "ERR ARG LIST"
    return query.list_topic(catalog, topic)


def dispatch(catalog, hist, tokens):
    command = parser.command_of(tokens)
    args = tokens[1:]
    if command in CHANGING:
        handler = CHANGING[command]
        history.begin(hist, catalog, command)
        text = handler(catalog, args)
        if not text.startswith("OK "):
            history.abort(hist)
        return text
    if command == "REC":
        return handle_recommend(catalog, args)
    if command == "LIST":
        return handle_list(catalog, args)
    if command == "STATS":
        if len(args) != 0:
            return "ERR ARGS STATS"
        return analytics.format_stats(catalog)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR ARGS UNDO"
        return history.undo(hist, catalog)
    if command == "QUIT":
        return None
    return "ERR CMD " + command


def run(lines, write):
    catalog = store.new_store()
    hist = history.new_history()
    for line in lines:
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        result = dispatch(catalog, hist, tokens)
        if result is None:
            break
        write(result)


def main():
    run(sys.stdin, lambda text: print(text))
    return 0


if __name__ == "__main__":
    sys.exit(main())
