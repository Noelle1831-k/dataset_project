import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(store_obj, hist, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADD":
        return [mutations.add_file(store_obj, hist, args)]
    if command == "UPDATE":
        return [mutations.update_file(store_obj, hist, args)]
    if command == "DEL":
        return [mutations.delete_file(store_obj, hist, args)]
    if command == "CHECK":
        if len(args) != 1:
            return ["ERR PARSE"]
        file_id = args[0]
        if not parser.valid_id(file_id):
            return ["ERR ARG"]
        record = store_obj.get(file_id)
        if record is None:
            return ["ERR NOTFOUND"]
        score, grade, issues = analytics.evaluate(record)
        return [f"CHECK {file_id} {score} {grade} {issues}"]
    if command == "RANK":
        if len(args) != 3:
            return ["ERR PARSE"]
        lang_filter = parser.parse_lang_filter(args[0])
        limit = parser.parse_int(args[1], 0, 1000)
        minimum = parser.parse_int(args[2], 0, 100)
        if lang_filter is None or limit is None or minimum is None:
            return ["ERR ARG"]
        return ranking.rank_lines(store_obj, lang_filter, limit, minimum)
    if command == "STATS":
        if len(args) != 1:
            return ["ERR PARSE"]
        lang_filter = parser.parse_lang_filter(args[0])
        if lang_filter is None:
            return ["ERR ARG"]
        return [analytics.statistics(store_obj, lang_filter, query.select)]
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR PARSE"]
        return [history.undo_last(store_obj, hist)]
    return ["ERR PARSE"]


def execute(text):
    lines = []
    state = store.Store()
    hist = history.History()
    for raw in text.splitlines():
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        try:
            lines.extend(dispatch(state, hist, tokens))
        except Exception:
            lines.append("ERR INTERNAL")
    return lines


def main():
    data = sys.stdin.read()
    for line in execute(data):
        print(line)


if __name__ == "__main__":
    main()
