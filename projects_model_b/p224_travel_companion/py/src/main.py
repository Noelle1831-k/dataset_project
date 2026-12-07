"""Command router and stdin -> stdout line loop."""

import sys

from domain import DomainError, MAX_BPS, STATUSES
from journal import JournalLog
from lexer import LexError, split_line, take_enum, take_int, take_word
from metrics import compute_report, render_inspect, render_rank, render_report, render_trip
from ops import OperationEngine
from registry import Registry
from search import filter_trips, leaderboard


class Router:
    """Dispatches one parsed verb to the engine surface."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def handle(self, verb, fields):
        """Return (output lines, stop flag)."""
        if verb in ("EXIT", "QUIT"):
            return [], True
        handler = getattr(self, "do_" + verb.lower(), None)
        if handler is None:
            return ["ERR UNKNOWN_CMD"], False
        try:
            return handler(fields), False
        except LexError as bad:
            return ["ERR " + bad.code], False
        except DomainError as bad:
            return ["ERR " + bad.code], False

    def do_register(self, fields):
        """REGISTER id=... name=... route=... dist=... mins=... budget=..."""
        trip_id = take_int(fields, "id")
        name = take_word(fields, "name")
        route = take_word(fields, "route")
        dist = take_int(fields, "dist")
        mins = take_int(fields, "mins")
        budget = take_int(fields, "budget")
        trip, err = self.engine.register(trip_id, name, route, dist, mins, budget)
        if err is not None:
            return ["ERR " + err]
        return ["OK REGISTER id=%d score=%d" % (trip.trip_id, trip.score)]

    def do_update(self, fields):
        """UPDATE id=... with any subset of scalar fields."""
        trip_id = take_int(fields, "id")
        patch = {}
        for key in ("dist", "mins", "budget"):
            if key in fields:
                patch[key] = take_int(fields, key)
        if "route" in fields:
            patch["route"] = take_word(fields, "route")
        if "status" in fields:
            patch["status"] = take_enum(fields, "status", STATUSES)
        trip, err = self.engine.update(trip_id, patch)
        if err is not None:
            return ["ERR " + err]
        return ["OK UPDATE id=%d status=%s score=%d" % (trip.trip_id, trip.status, trip.score)]

    def do_remove(self, fields):
        """REMOVE id=..."""
        trip_id = take_int(fields, "id")
        trip, err = self.engine.remove(trip_id)
        if err is not None:
            return ["ERR " + err]
        return ["OK REMOVE id=%d" % trip.trip_id]

    def do_rollback(self, fields):
        """ROLLBACK [steps=<n>]"""
        steps = take_int(fields, "steps", 1)
        if steps < 0:
            return ["ERR BAD_STEPS"]
        applied, depth = self.engine.rollback(steps)
        return ["ROLLBACK ok=%d depth=%d" % (applied, depth)]

    def do_filter(self, fields):
        """FILTER with optional route/min/max/status/order predicates."""
        route = take_word(fields, "route", None) if "route" in fields else None
        lo = take_int(fields, "min") if "min" in fields else None
        hi = take_int(fields, "max") if "max" in fields else None
        status = take_enum(fields, "status", STATUSES) if "status" in fields else None
        order = take_enum(fields, "order", ("ASC", "DESC"), "ASC")
        for bound in (lo, hi):
            if bound is not None and (bound < 0 or bound > MAX_BPS):
                return ["ERR BAD_RANGE"]
        if lo is not None and hi is not None and lo > hi:
            return ["ERR BAD_RANGE"]
        found = filter_trips(self.registry, route, lo, hi, status, order == "DESC")
        lines = ["FILTER count=%d" % len(found)]
        for trip in found:
            lines.append(render_trip(trip))
        return lines

    def do_leaderboard(self, fields):
        """LEADERBOARD [k=<n>] [route=...] [status=...]"""
        k = take_int(fields, "k", 5)
        if k < 0:
            return ["ERR BAD_K"]
        route = take_word(fields, "route") if "route" in fields else None
        status = take_enum(fields, "status", STATUSES) if "status" in fields else None
        ranked = leaderboard(self.registry, k, route, status)
        lines = ["LEADERBOARD count=%d" % len(ranked)]
        for index, trip in enumerate(ranked, start=1):
            lines.append(render_rank(index, trip))
        return lines

    def do_report(self, fields):
        """REPORT — aggregate rollup over the whole registry."""
        return [render_report(compute_report(self.registry))]

    def do_inspect(self, fields):
        """INSPECT id=..."""
        trip_id = take_int(fields, "id")
        trip = self.registry.get(trip_id)
        if trip is None:
            return ["ERR NOT_FOUND"]
        return [render_inspect(trip, self.journal.depth())]


def run(stream):
    """Consume stdin lines and emit canonical responses."""
    router = Router()
    for raw in stream:
        line = raw.rstrip("\n")
        try:
            verb, fields = split_line(line)
        except LexError as bad:
            sys.stdout.write("ERR " + bad.code + "\n")
            continue
        if verb is None:
            continue
        lines, stop = router.handle(verb, fields)
        for out in lines:
            sys.stdout.write(out + "\n")
        if stop:
            return 0
    return 0


def main():
    """Process entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
