"""Stateful resort operations and policy rules."""
from domain import State, make_facility, restore
from registry import Registry
from lexer import parse_int, parse_id, parse_kind, require, only

INT_MAX = 1000000000


class Operations:
    """Mutation engine for construction, service ticks, and rollback."""

    def __init__(self):
        self.state = State()
        self.registry = Registry()
        self.ready = False

    def init(self, args):
        """Reset economy, facilities, and the caller's journal."""
        err = only(args, ("budget", "target")) or require(args, ("budget", "target"))
        if err:
            return [], err
        budget, err = parse_int(args["budget"], 0, INT_MAX)
        if err:
            return [], err
        target, err = parse_int(args["target"], 0, INT_MAX)
        if err:
            return [], err
        self.state = State(budget, target)
        self.registry.clear()
        self.ready = True
        return ["OK INIT budget=%d target=%d reputation=0 facilities=0 version=0"
                % (budget, target)], None

    def build(self, args):
        """Construct a facility when the budget permits."""
        err = only(args, ("id", "kind", "cost", "appeal", "capacity"))
        err = err or require(args, ("id", "kind", "cost", "appeal", "capacity"))
        if err:
            return [], err
        fid, err = parse_id(args["id"])
        kind, err = parse_kind(args["kind"]) if not err else (None, err)
        cost, err = parse_int(args["cost"], 0, INT_MAX) if not err else (None, err)
        appeal, err = parse_int(args["appeal"], 0, 1000) if not err else (None, err)
        capacity, err = parse_int(args["capacity"], 0, 10000) if not err else (None, err)
        if err:
            return [], err
        if self.registry.get(fid) is not None:
            return [], "DUP"
        if cost > self.state.budget:
            return [], "BUDGET"
        self.registry.add(make_facility(fid, kind, cost, appeal, capacity))
        self.state.budget -= cost
        return ["OK BUILD id=%s budget=%d facilities=%d"
                % (fid, self.state.budget, self.registry.count())], None

    def update(self, args):
        """Change the appeal and capacity of an existing facility."""
        err = only(args, ("id", "appeal", "capacity"))
        err = err or require(args, ("id", "appeal", "capacity"))
        if err:
            return [], err
        fid, err = parse_id(args["id"])
        appeal, err = parse_int(args["appeal"], 0, 1000) if not err else (None, err)
        capacity, err = parse_int(args["capacity"], 0, 10000) if not err else (None, err)
        if err:
            return [], err
        if self.registry.update(fid, appeal, capacity) is None:
            return [], "NOTFOUND"
        return ["OK UPDATE id=%s appeal=%d capacity=%d" % (fid, appeal, capacity)], None

    def remove(self, args):
        """Remove a facility without returning construction cost."""
        err = only(args, ("id",)) or require(args, ("id",))
        if err:
            return [], err
        fid, err = parse_id(args["id"])
        if err:
            return [], err
        if self.registry.remove(fid) is None:
            return [], "NOTFOUND"
        return ["OK REMOVE id=%s facilities=%d" % (fid, self.registry.count())], None

    def tick(self, args):
        """Serve guests using deterministic capacity and appeal arithmetic."""
        err = only(args, ("guests", "spend"))
        err = err or require(args, ("guests", "spend"))
        if err:
            return [], err
        guests, err = parse_int(args["guests"], 0, INT_MAX)
        spend, err = parse_int(args["spend"], 0, INT_MAX) if not err else (None, err)
        if err:
            return [], err
        items = self.registry.all()
        if not items:
            return [], "EMPTY"
        capacity = sum(item.capacity for item in items)
        served = min(guests, capacity)
        occupancy = served * 10000 // capacity if capacity > 0 else 0
        quality = (sum(item.appeal for item in items) // len(items)) * 10
        satisfaction = (occupancy + quality) // 2
        revenue = served * spend
        upkeep = sum(item.cost // 100 + 1 for item in items)
        profit = revenue - upkeep
        self.state.budget += profit
        self.state.reputation += satisfaction // 10
        self.state.ticks += 1
        self.state.guests += served
        self.state.revenue += revenue
        return ["OK TICK served=%d revenue=%d profit=%d budget=%d reputation=%d status=%s"
                % (served, revenue, profit, self.state.budget,
                   self.state.reputation, self.state.status())], None

    def rollback(self, journal, args):
        """Restore a journal snapshot and truncate later history."""
        err = only(args, ("n",)) or require(args, ("n",))
        if err:
            return [], err
        steps, err = parse_int(args["n"], 0, INT_MAX)
        if err:
            return [], err
        snapshot = journal.rollback(steps)
        if snapshot is None:
            return [], "ROLLBACK"
        self.state, facilities = restore(snapshot)
        self.registry.restore(facilities)
        return ["OK ROLLBACK n=%d version=%d facilities=%d budget=%d"
                % (steps, journal.version(), self.registry.count(), self.state.budget)], None
