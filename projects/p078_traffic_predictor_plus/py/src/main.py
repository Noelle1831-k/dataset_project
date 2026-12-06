"""stdin -> stdout command router for the traffic prediction engine."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import check_arity, parse_bounded, tokenize, valid_id
from store import Store


class Engine:
    """Holds the live segment table and its undo history."""

    def __init__(self):
        self.store = Store()
        self.undo = history.UndoStack()

    def predict(self, tokens):
        if not check_arity(tokens, 3):
            return "ERR ARG"
        sid = tokens[1]
        if not valid_id(sid):
            return "ERR BADID"
        segment = self.store.get(sid)
        if segment is None:
            return "ERR NOID"
        hour = parse_bounded(tokens[2], 0, 23)
        if hour is None:
            return "ERR RANGE"
        return "PRED " + sid + " " + str(query.predict_score(segment, hour))

    def route(self, tokens):
        if not check_arity(tokens, 4):
            return "ERR ARG"
        source = tokens[1]
        target = tokens[2]
        if not valid_id(source) or not valid_id(target):
            return "ERR BADID"
        hour = parse_bounded(tokens[3], 0, 23)
        if hour is None:
            return "ERR RANGE"
        found = query.shortest_path(self.store, source, target, hour)
        if found is None:
            return "ROUTE NOPATH"
        cost, hops, path = found
        return "ROUTE " + str(cost) + " " + str(hops) + " " + "-".join(path)

    def handle(self, tokens):
        command = tokens[0]
        if command == "ADD":
            return [mutations.cmd_add(self.store, self.undo, tokens)]
        if command == "OBS":
            return [mutations.cmd_obs(self.store, self.undo, tokens)]
        if command == "INC":
            return [mutations.cmd_inc(self.store, self.undo, tokens)]
        if command == "PRED":
            return [self.predict(tokens)]
        if command == "ROUTE":
            return [self.route(tokens)]
        if command == "RANK":
            if not check_arity(tokens, 3):
                return ["ERR ARG"]
            k = parse_bounded(tokens[1], 1, 1000)
            hour = parse_bounded(tokens[2], 0, 23)
            if k is None or hour is None:
                return ["ERR RANGE"]
            return ranking.format_rank(self.store, k, hour)
        if command == "STATS":
            if not check_arity(tokens, 2):
                return ["ERR ARG"]
            hour = parse_bounded(tokens[1], 0, 23)
            if hour is None:
                return ["ERR RANGE"]
            return [analytics.format_stats(self.store, hour)]
        if command == "UNDO":
            if not check_arity(tokens, 1):
                return ["ERR ARG"]
            frame = self.undo.undo()
            if frame is None:
                return ["ERR STATE"]
            self.store = history.restore(self.store, frame)
            return ["OK UNDO"]
        return ["ERR PARSE"]


def main():
    engine = Engine()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in engine.handle(tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
