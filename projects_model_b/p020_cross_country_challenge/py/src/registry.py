"""Indexed rig repository with aggregate counters and snapshot helpers."""

from domain import MAX_RESULTS, MAX_RIGS, STAGES, Vehicle


class Repository:
    """Holds vehicles, race results and monotonically increasing sequence ids."""

    def __init__(self):
        self.vehicles = {}
        self.results = []
        self.seq = 0

    def size(self):
        """Number of registered rigs."""
        return len(self.vehicles)

    def at_limit(self):
        """True when no further rig may be registered."""
        return len(self.vehicles) >= MAX_RIGS

    def result_limit(self):
        """True when the result table is saturated."""
        return len(self.results) >= MAX_RESULTS

    def add(self, vehicle):
        """Insert a rig keyed by its identifier."""
        self.vehicles[vehicle.vid] = vehicle

    def get(self, vid):
        """Lookup helper returning a Vehicle or None."""
        if vid in self.vehicles:
            return self.vehicles[vid]
        return None

    def tuned(self, vid, power, grip):
        """Return a retuned copy while preserving class and durability."""
        base = self.vehicles[vid]
        fresh = Vehicle(base.vid, base.cls, power, grip, base.durability)
        self.vehicles[vid] = fresh
        return fresh

    def next_seq(self):
        """Allocate the next global result sequence number."""
        self.seq += 1
        return self.seq

    def add_result(self, vid, stage, time):
        """Append one timed run to the indexed result table."""
        record = {"vid": vid, "stage": stage, "time": time,
                  "seq": self.next_seq()}
        self.results.append(record)
        return record

    def best_time(self, vid, stage):
        """Best known time for a rig/stage pair, or None."""
        best = None
        for record in self.results:
            if record["vid"] != vid or record["stage"] != stage:
                continue
            if best is None or record["time"] < best:
                best = record["time"]
        return best

    def rig_stages(self, vid):
        """Stages a rig has already raced, in canonical stage order."""
        raced = set()
        for record in self.results:
            if record["vid"] == vid:
                raced.add(record["stage"])
        return [stage for stage in STAGES if stage in raced]

    def races_for(self, vid):
        """Count timed runs recorded for a rig."""
        return sum(1 for record in self.results if record["vid"] == vid)

    def snapshot(self):
        """Capture the full mutable state for journal rollback."""
        return (dict(self.vehicles), [dict(r) for r in self.results], self.seq)

    def restore(self, snapshot):
        """Reinstate a previously captured state tuple."""
        vehicles, results, seq = snapshot
        self.vehicles = dict(vehicles)
        self.results = [dict(r) for r in results]
        self.seq = seq
