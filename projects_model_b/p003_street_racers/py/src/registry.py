"""Indexed racer repository and append-only race result ledger."""

from domain import racer_from_snapshot


class Registry:
    """Owns garage entries and the flat result history used by metrics."""

    def __init__(self, max_racers=8):
        self.max_racers = max_racers
        self.racers = []
        self.results = []

    def reset(self, max_racers):
        self.max_racers = max_racers
        self.racers = []
        self.results = []

    def count(self):
        return len(self.racers)

    def add(self, racer):
        if len(self.racers) >= self.max_racers:
            return False
        self.racers.append(racer)
        return True

    def find(self, rid):
        for racer in self.racers:
            if racer.rid == rid:
                return racer
        return None

    def record(self, racer, score, busted):
        self.results.append({
            "rid": racer.rid, "klass": racer.klass,
            "score": score, "busted": busted,
        })

    def snapshot(self):
        return {"racers": [r.snapshot() for r in self.racers],
                "result_count": len(self.results)}

    def restore(self, state):
        self.racers = [racer_from_snapshot(item) for item in state["racers"]]
        self.results = self.results[:state["result_count"]]

    def result_count(self):
        return len(self.results)
