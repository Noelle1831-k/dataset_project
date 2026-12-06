import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store


def run(store, hist, tokens):
    """Dispatch one tokenized command line and return output lines."""
    if not tokens:
        return []
    verb = tokens[0]
    rest = tokens[1:]
    if verb == "ADD" or verb == "INCOME":
        kind = "exp" if verb == "ADD" else "inc"
        if len(rest) < 2 or len(rest) > 3:
            return ["ERR SYNTAX"]
        category = parser.parse_word(rest[0])
        amount = parser.parse_positive(rest[1])
        note = parser.parse_word(rest[2]) if len(rest) == 3 else None
        return [mutations.add_entry(store, hist, kind, category, amount, note)]
    if verb == "DEL":
        if len(rest) != 1:
            return ["ERR SYNTAX"]
        eid = parser.parse_positive(rest[0])
        return [mutations.delete_entry(store, hist, eid)]
    if verb == "UPD":
        if len(rest) != 2:
            return ["ERR SYNTAX"]
        eid = parser.parse_positive(rest[0])
        amount = parser.parse_positive(rest[1])
        return [mutations.update_amount(store, hist, eid, amount)]
    if verb == "LIMIT":
        if len(rest) != 1:
            return ["ERR SYNTAX"]
        limit = parser.parse_positive(rest[0])
        return [mutations.set_limit(store, hist, limit)]
    if verb == "UNDO":
        if len(rest) != 0:
            return ["ERR SYNTAX"]
        return [mutations.undo(store, hist)]
    if verb == "LIST":
        if len(rest) > 1:
            return ["ERR SYNTAX"]
        category = parser.parse_word(rest[0]) if rest else None
        return query.list_lines(store.entries, category)
    if verb == "TOP":
        if len(rest) != 1:
            return ["ERR SYNTAX"]
        k = parser.parse_positive(rest[0])
        return ranking.top_k(store.entries, k)
    if verb == "STATS":
        if len(rest) != 0:
            return ["ERR SYNTAX"]
        return analytics.stats_lines(store.entries, store.limit, ranking.best_category(store.entries))
    if verb == "BALANCE":
        if len(rest) != 0:
            return ["ERR SYNTAX"]
        return [analytics.balance_line(store.entries, store.limit)]
    return ["ERR SYNTAX"]


def main():
    store = Store()
    hist = History()
    out = []
    for raw in sys.stdin:
        tokens = parser.split_line(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            lines = run(store, hist, tokens)
        except parser.ParseError as exc:
            lines = ["ERR " + exc.code]
        for line in lines:
            out.append(line)
    if out:
        print("\n".join(out))


if __name__ == "__main__":
    main()
