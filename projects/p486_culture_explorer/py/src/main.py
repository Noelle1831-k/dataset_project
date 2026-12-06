"""stdin -> stdout command dispatcher for the Culture Explorer engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, hist, argv):
    cmd = argv[0]
    rest = argv[1:]
    if cmd == "ADD":
        return mutations.add(st, hist, rest)
    if cmd == "UPDATE":
        return mutations.update(st, hist, rest)
    if cmd == "DEL":
        return mutations.delete(st, hist, rest)
    if cmd == "UNDO":
        if len(rest) != 0:
            return ["ERR ARGC"]
        return hist.undo(st)
    if cmd == "LIST":
        if len(rest) != 2:
            return ["ERR ARGC"]
        medium, culture = rest
        if not parser.is_star(medium) and not parser.is_medium(medium):
            return ["ERR MEDIUM"]
        if not parser.is_star(culture) and not parser.is_word(culture, 32):
            return ["ERR CULTURE"]
        return query.render(query.list_items(st, medium, culture))
    if cmd == "RANK":
        if len(rest) != 2:
            return ["ERR ARGC"]
        medium, k_tok = rest
        if not parser.is_star(medium) and not parser.is_medium(medium):
            return ["ERR MEDIUM"]
        ok, k = parser.parse_int(k_tok)
        if not ok or k < 1 or k > 1000:
            return ["ERR K"]
        return ranking.render(ranking.top_k(st, medium, k))
    if cmd == "STATS":
        if len(rest) != 0:
            return ["ERR ARGC"]
        return analytics.summarize(st)
    return ["ERR CMD"]


def main():
    st = store.Store()
    hist = history.History()
    for line in sys.stdin:
        argv = parser.tokenize(line)
        if not argv:
            continue
        if argv[0] == "QUIT" or argv[0] == "EOF":
            if len(argv) > 1:
                print("ERR ARGC")
                continue
            break
        lines = dispatch(st, hist, argv)
        for text in lines:
            print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
