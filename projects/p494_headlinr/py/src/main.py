"""Headlinr CLI entry point: stdin line protocol router."""

import sys

import analytics
import mutations
import parser
import query
import ranking
import store as store_mod
from history import History

WILDCARD = "*"


class Engine:
    """Holds the mutable runtime state for one protocol session."""

    def __init__(self):
        self.store = store_mod.Store()
        self.hist = History()

    def dispatch(self, tokens):
        if not tokens:
            return []
        cmd = parser.parse_upper(tokens[0])
        if cmd == "ADD":
            return self.do_add(tokens)
        if cmd == "PREF":
            return self.do_pref(tokens)
        if cmd == "DROP":
            return self.do_drop(tokens)
        if cmd == "UPDATE":
            return self.do_update(tokens)
        if cmd == "DEL":
            return self.do_del(tokens)
        if cmd == "UNDO":
            return self.do_undo(tokens)
        if cmd == "TOP":
            return self.do_top(tokens)
        if cmd == "LIST":
            return self.do_list(tokens)
        if cmd == "GET":
            return self.do_get(tokens)
        if cmd == "BOOK":
            return self.do_book(tokens)
        if cmd == "STATS":
            return self.do_stats(tokens)
        return ["ERR CMD"]

    def do_add(self, tokens):
        if not parser.require_count(tokens, 6, 7):
            return ["ERR ARG"]
        aid = tokens[1]
        topic = tokens[2]
        source = tokens[3]
        if not parser.is_ident(aid):
            return ["ERR ARG"]
        if not parser.is_ident(topic) or not parser.is_ident(source):
            return ["ERR ARG"]
        score = parser.parse_uint(tokens[4], 0, parser.MAX_SCORE)
        words = parser.parse_uint(tokens[5], 1, parser.MAX_WORDS)
        if score is None or words is None:
            return ["ERR ARG"]
        mark = 0
        if len(tokens) == 7:
            if parser.parse_upper(tokens[6]) == "B":
                mark = 1
            else:
                mark = parser.parse_flag(tokens[6])
            if mark is None:
                return ["ERR ARG"]
        out = mutations.add_article(self.store, self.hist, aid, topic, source, score, words, mark)
        return [out]

    def do_pref(self, tokens):
        if len(tokens) != 4:
            return ["ERR ARG"]
        kind = parser.parse_upper(tokens[1])
        if kind != "T" and kind != "S":
            return ["ERR ARG"]
        if not parser.is_ident(tokens[2]):
            return ["ERR ARG"]
        weight = parser.parse_uint(tokens[3], 1, parser.MAX_WEIGHT)
        if weight is None:
            return ["ERR ARG"]
        out = mutations.set_preference(self.store, self.hist, kind, tokens[2], weight)
        return [out]

    def do_drop(self, tokens):
        if len(tokens) != 3:
            return ["ERR ARG"]
        kind = parser.parse_upper(tokens[1])
        if kind != "T" and kind != "S":
            return ["ERR ARG"]
        if not parser.is_ident(tokens[2]):
            return ["ERR ARG"]
        out = mutations.drop_preference(self.store, self.hist, kind, tokens[2])
        return [out]

    def do_update(self, tokens):
        if len(tokens) != 4:
            return ["ERR ARG"]
        aid = tokens[1]
        if not parser.is_ident(aid):
            return ["ERR ARG"]
        score = parser.parse_uint(tokens[2], 0, parser.MAX_SCORE)
        words = parser.parse_uint(tokens[3], 1, parser.MAX_WORDS)
        if score is None or words is None:
            return ["ERR ARG"]
        return [mutations.update_article(self.store, self.hist, aid, score, words)]

    def do_del(self, tokens):
        if len(tokens) != 2:
            return ["ERR ARG"]
        if not parser.is_ident(tokens[1]):
            return ["ERR ARG"]
        return [mutations.delete_article(self.store, self.hist, tokens[1])]

    def do_undo(self, tokens):
        if not parser.require_count(tokens, 1, 2):
            return ["ERR ARG"]
        steps = 1
        if len(tokens) == 2:
            parsed = parser.parse_uint(tokens[1], 1, parser.MAX_WORDS)
            if parsed is None:
                return ["ERR ARG"]
            steps = parsed
        if not self.hist.can_undo():
            return ["ERR EMPTY"]
        return [mutations.undo(self.store, self.hist, steps)]

    def do_top(self, tokens):
        if len(tokens) != 2:
            return ["ERR ARG"]
        raw = tokens[1]
        if not raw.isdigit():
            return ["ERR ARG"]
        k = int(raw)
        if k < 1 or k > 100:
            return ["ERR RANGE"]
        picked = ranking.top_k(self.store, k)
        lines = ["OK TOP " + str(k)]
        place = 1
        for art in picked:
            rel = ranking.relevance(self.store, art)
            lines.append(str(place) + " " + art.aid + " " + str(rel))
            place += 1
        lines.append("END")
        return lines

    def do_list(self, tokens):
        if not parser.require_count(tokens, 1, 3):
            return ["ERR ARG"]
        topic = None
        source = None
        if len(tokens) >= 2:
            if tokens[1] != WILDCARD:
                if not parser.is_ident(tokens[1]):
                    return ["ERR ARG"]
                topic = tokens[1]
        if len(tokens) == 3:
            if tokens[2] != WILDCARD:
                if not parser.is_ident(tokens[2]):
                    return ["ERR ARG"]
                source = tokens[2]
        rows = query.list_rows(self.store, topic, source)
        lines = ["OK LIST " + str(len(rows))]
        for aid, rel in rows:
            lines.append(aid + " " + str(rel))
        lines.append("END")
        return lines

    def do_get(self, tokens):
        if len(tokens) != 2:
            return ["ERR ARG"]
        if not parser.is_ident(tokens[1]):
            return ["ERR ARG"]
        art = query.find_by_id(self.store, tokens[1])
        if art is None:
            return ["ERR NOENT"]
        lines = ["OK GET " + art.aid]
        for row in query.detail_lines(self.store, art):
            lines.append(row)
        lines.append("END")
        return lines

    def do_book(self, tokens):
        if len(tokens) != 3:
            return ["ERR ARG"]
        if not parser.is_ident(tokens[1]):
            return ["ERR ARG"]
        flag = parser.parse_flag(tokens[2])
        if flag is None:
            return ["ERR ARG"]
        return [mutations.set_bookmark(self.store, self.hist, tokens[1], flag)]

    def do_stats(self, tokens):
        if len(tokens) != 1:
            return ["ERR ARG"]
        lines = ["OK STATS"]
        for row in analytics.format_stats(self.store):
            lines.append(row)
        lines.append("END")
        return lines


def run_stream(stream):
    """Drive the protocol until EOF or an explicit QUIT/EOF token."""
    engine = Engine()
    for raw in stream:
        tokens = parser.split_line(raw)
        if not tokens:
            continue
        head = parser.parse_upper(tokens[0])
        if head == "QUIT":
            break
        if head == "EOF":
            break
        for line in engine.dispatch(tokens):
            print(line)


def main():
    run_stream(sys.stdin)


if __name__ == "__main__":
    main()
