"""Command router and stdin-driven execution loop for the analyzer."""

import sys

import analytics
import history
import mutations
import parser as pc
import query
import ranking
import store as st


class Engine:
    """Hold the live directory table and its undo journal."""

    def __init__(self):
        self.store = st.Store()
        self.journal = history.History()

    def dispatch(self, tokens):
        command = tokens[0]
        if command == "ADD":
            return self.do_add(tokens)
        if command == "UPDATE":
            return self.do_update(tokens)
        if command == "DEL":
            return self.do_delete(tokens)
        if command == "PURGE":
            return self.do_purge(tokens)
        if command == "UNDO":
            if len(tokens) != 1:
                return ["ERR ARGS"]
            return [history.replay(self.store, self.journal)]
        if command == "QUERY":
            return self.do_query(tokens)
        if command == "TOP":
            return self.do_top(tokens)
        if command == "STATS":
            if len(tokens) != 1:
                return ["ERR ARGS"]
            return [analytics.format_stats(analytics.compute_stats(self.store))]
        return ["ERR UNKNOWN_CMD"]

    def do_add(self, tokens):
        if len(tokens) != 6:
            return ["ERR ARGS"]
        did = pc.parse_id(tokens[1])
        if did is None:
            return ["ERR BAD_ID"]
        if not pc.valid_word(tokens[2], pc.MAX_NAME):
            return ["ERR BAD_NAME"]
        size = pc.parse_uint(tokens[3], pc.MAX_BYTES)
        if size is None:
            return ["ERR BAD_SIZE"]
        if pc.parse_owner(tokens[4]) is None:
            return ["ERR BAD_OWNER"]
        depth = pc.parse_uint(tokens[5], pc.MAX_DEPTH)
        if depth is None:
            return ["ERR BAD_DEPTH"]
        return [mutations.apply_add(self.store, self.journal, did, tokens[2], size, tokens[4], depth)]

    def do_update(self, tokens):
        if len(tokens) != 3:
            return ["ERR ARGS"]
        did = pc.parse_id(tokens[1])
        if did is None:
            return ["ERR BAD_ID"]
        size = pc.parse_uint(tokens[2], pc.MAX_BYTES)
        if size is None:
            return ["ERR BAD_SIZE"]
        return [mutations.apply_update(self.store, self.journal, did, size)]

    def do_delete(self, tokens):
        if len(tokens) != 2:
            return ["ERR ARGS"]
        did = pc.parse_id(tokens[1])
        if did is None:
            return ["ERR BAD_ID"]
        return [mutations.apply_delete(self.store, self.journal, did)]

    def do_purge(self, tokens):
        if len(tokens) != 2:
            return ["ERR ARGS"]
        owner = pc.parse_owner(tokens[1])
        if owner is None:
            return ["ERR BAD_OWNER"]
        return [mutations.apply_purge(self.store, self.journal, owner)]

    def do_query(self, tokens):
        if len(tokens) != 4:
            return ["ERR ARGS"]
        bounds = pc.parse_bounds(tokens[1], tokens[2])
        if bounds is None:
            return ["ERR BAD_RANGE"]
        owner = tokens[3]
        if owner != "*" and pc.parse_owner(owner) is None:
            return ["ERR BAD_OWNER"]
        rows = query.query_range(self.store, bounds[0], bounds[1], owner)
        lines = ["OK QUERY %d" % len(rows)]
        lines.extend(query.render_rows(rows))
        return lines

    def do_top(self, tokens):
        if len(tokens) != 2:
            return ["ERR ARGS"]
        k = pc.parse_uint(tokens[1], pc.MAX_ID)
        if k is None or k < 1:
            return ["ERR BAD_K"]
        rows = ranking.top_k(self.store, k)
        lines = ["OK TOP %d" % len(rows)]
        lines.extend(ranking.render_ranked(rows))
        return lines


def run(argv):
    """Read commands until QUIT or EOF; every line produces zero or more rows."""
    engine = Engine()
    for raw in sys.stdin:
        tokens = pc.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for line in engine.dispatch(tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.argv))
