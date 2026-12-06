"""Travel Navigator command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def handle(store, line):
    tokens = parser.split_line(line)
    if not tokens:
        return None
    cmd = tokens[0]
    if cmd == "ADDPLACE":
        if len(tokens) != 4:
            return "ERR SYNTAX"
        pid = parser.parse_id(tokens[1])
        name = parser.parse_word(tokens[2])
        if pid is None or name is None:
            return "ERR ARG"
        cat = parser.parse_category(tokens[3])
        if cat is None:
            return "ERR CATEGORY"
        return mutations.add_place(store, pid, name, cat)
    if cmd == "ADDROUTE":
        if len(tokens) != 5:
            return "ERR SYNTAX"
        src = parser.parse_id(tokens[1])
        dst = parser.parse_id(tokens[2])
        minutes = parser.parse_int(tokens[3], 1, parser.MAX_MINUTES)
        if src is None or dst is None or minutes is None:
            return "ERR ARG"
        mode = parser.parse_mode(tokens[4])
        if mode is None:
            return "ERR MODE"
        if src == dst:
            return "ERR SELF_ROUTE"
        return mutations.add_route(store, src, dst, minutes, mode)
    if cmd == "DELPLACE":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        pid = parser.parse_id(tokens[1])
        if pid is None:
            return "ERR ARG"
        return mutations.del_place(store, pid)
    if cmd == "MARK":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        pid = parser.parse_id(tokens[1])
        flag = parser.parse_flag(tokens[2])
        if pid is None or flag is None:
            return "ERR ARG"
        return mutations.mark(store, pid, flag)
    if cmd == "CONTACT":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        pid = parser.parse_id(tokens[1])
        phone = parser.parse_phone(tokens[2])
        if pid is None or phone is None:
            return "ERR ARG"
        return mutations.contact(store, pid, phone)
    if cmd == "ROUTE":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        src = parser.parse_id(tokens[1])
        dst = parser.parse_id(tokens[2])
        if src is None or dst is None:
            return "ERR ARG"
        if not store.has_place(src) or not store.has_place(dst):
            return "ERR NO_PLACE"
        return query.route(store, src, dst)
    if cmd == "NEARBY":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        pid = parser.parse_id(tokens[1])
        k = parser.parse_int(tokens[2], 1, 1000)
        if pid is None or k is None:
            return "ERR ARG"
        if not store.has_place(pid):
            return "ERR NO_PLACE"
        return query.nearby(store, pid, k)
    if cmd == "RANK":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        k = parser.parse_int(tokens[1], 1, 1000)
        if k is None:
            return "ERR ARG"
        return ranking.rank(store, k)
    if cmd == "STATS":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return analytics.stats(store)
    if cmd == "UNDO":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return history.undo(store)
    if cmd == "QUIT":
        return " QUIT"
    return "ERR SYNTAX"


def run(stream):
    store = Store()
    for raw in stream:
        line = raw.rstrip("\n")
        result = handle(store, line)
        if result is None:
            continue
        if result == " QUIT":
            break
        print(result)
    return 0


def main():
    code = run(sys.stdin)
    sys.exit(code)


if __name__ == "__main__":
    main()
