"""Command router and stdin to stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
from store import Store

PROMPT_EXIT = 0


class Engine:
    """Holds the store plus undo stack and dispatches each line."""

    def __init__(self):
        self.store = Store()
        self.history = history.History()

    def snapshot(self):
        return history.snapshot(self.store)

    def do_init(self, tokens):
        if len(tokens) != 1:
            return "ERR ARG"
        cap = parser.to_int(tokens[0])
        if cap is None:
            return "ERR ARG"
        if cap < 8 or cap > 512:
            return "ERR RANGE"
        self.store.reset(cap)
        self.history.clear()
        return "OK INIT"

    def do_car(self, tokens):
        if len(tokens) != 6:
            return "ERR ARG"
        if not parser.is_ident(tokens[0]):
            return "ERR ID"
        car, err = mutations.build_car(tokens)
        if err is not None:
            return "ERR " + err
        self.history.push(self.snapshot())
        if not self.store.put_car(car):
            self.history.undo(self.store, 1)
            return "ERR CAP"
        return "OK CAR " + car.cid

    def do_track(self, tokens):
        if len(tokens) != 4:
            return "ERR ARG"
        if not parser.is_ident(tokens[0]):
            return "ERR ID"
        track, err = mutations.build_track(tokens)
        if err is not None:
            return "ERR " + err
        self.history.push(self.snapshot())
        if not self.store.put_track(track):
            self.history.undo(self.store, 1)
            return "ERR CAP"
        return "OK TRACK " + track.tid

    def do_race(self, tokens):
        if not self.store.initialized:
            return "ERR STATE"
        if len(tokens) < 4:
            return "ERR ARG"
        if not parser.is_ident(tokens[0]):
            return "ERR ID"
        race, err = mutations.build_race(self.store, tokens)
        if err is not None:
            return "ERR " + err
        self.history.push(self.snapshot())
        if not self.store.put_race(race):
            self.history.undo(self.store, 1)
            return "ERR CAP"
        return "OK RACE %s %d" % (race.rid, len(race.cars))

    def do_tick(self, tokens):
        if len(tokens) != 2:
            return "ERR ARG"
        race = self.store.races.get(tokens[0])
        if race is None:
            return "ERR NOENT"
        steps = parser.to_int(tokens[1])
        if steps is None:
            return "ERR ARG"
        if steps < 1 or steps > 50:
            return "ERR RANGE"
        self.history.push(self.snapshot())
        leader = mutations.advance(self.store, race, steps)
        return "OK TICK %s %d %s %d" % (
            race.rid,
            race.tick,
            leader.cid,
            leader.progress,
        )

    def do_undo(self, tokens):
        if len(tokens) != 1:
            return "ERR ARG"
        want = parser.to_int(tokens[0])
        if want is None:
            return "ERR ARG"
        if want < 1 or want > 32:
            return "ERR RANGE"
        if self.history.depth() == 0:
            return "ERR STATE"
        done = self.history.undo(self.store, want)
        return "OK UNDO %d" % done

    def do_stats(self, tokens):
        if len(tokens) != 1:
            return "ERR ARG"
        race = self.store.races.get(tokens[0])
        if race is None:
            return "ERR NOENT"
        return analytics.stats_line(race)

    def dispatch(self, line):
        tokens = parser.tokenize(line)
        if not tokens:
            return None
        name, payload = parser.parse_command(tokens)
        if name == "QUIT":
            return "__EXIT__"
        if name == "INIT":
            return self.do_init(payload)
        if not self.store.initialized:
            return "ERR STATE"
        if name == "CAR":
            return self.do_car(payload)
        if name == "TRACK":
            return self.do_track(payload)
        if name == "RACE":
            return self.do_race(payload)
        if name == "TICK":
            return self.do_tick(payload)
        if name == "UNDO":
            return self.do_undo(payload)
        if name == "QUERY":
            return query.handle_query(self.store, payload)
        if name == "STATS":
            return self.do_stats(payload)
        return "ERR ARG"


def run():
    """Read stdin line by line, echoing one result line per command."""
    engine = Engine()
    for raw in sys.stdin:
        result = engine.dispatch(raw)
        if result is None:
            continue
        if result == "__EXIT__":
            return PROMPT_EXIT
        print(result)
    return PROMPT_EXIT


if __name__ == "__main__":
    sys.exit(run())
