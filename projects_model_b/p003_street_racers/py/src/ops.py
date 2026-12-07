"""Stateful garage operations, scoring policy, and rollback-aware tuning."""

from lexer import parse_int, parse_name, decode_choice, reject_extra
from domain import CLASSES, ROUTES, STATS, create_racer, clamp_stat, get_stat, set_stat


def missing(args, names):
    """Return True if one required grammar key is absent."""
    for name in names:
        if name not in args:
            return True
    return False


def route_score(racer, route, traffic, heat):
    """Deterministic integer score before the bust policy is applied."""
    if route == "city":
        base = 2 * racer.speed + 3 * racer.handling + 2 * racer.nitro + 40
        hazard = 35 * traffic + 25 * heat
    elif route == "highway":
        base = 4 * racer.speed + racer.handling + 2 * racer.nitro + 40
        hazard = 30 * traffic + 30 * heat
    else:
        base = 2 * racer.speed + 2 * racer.handling + 4 * racer.nitro + 40
        hazard = 45 * traffic + 20 * heat
    score = base - hazard
    return score if score > 0 else 0


def busted_on(racer, route, traffic, heat):
    """Apply the two explicit enforcement branches."""
    if heat >= 8 and racer.handling < 60:
        return 1
    if route == "alley" and traffic >= 7 and racer.speed >= 85:
        return 1
    return 0


class OperationEngine:
    """Mutating command service; every successful mutation is journaled."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        required = ("id", "crew", "class", "speed", "handling", "nitro")
        if missing(args, required) or reject_extra(args, required):
            return ["ERR ARG"]
        rid = parse_name(args["id"])
        crew = parse_name(args["crew"])
        klass = decode_choice(args["class"], CLASSES)
        stats = [parse_int(args[k], 0, 100) for k in ("speed", "handling", "nitro")]
        if rid is None or crew is None or klass is None or None in stats:
            return ["ERR ARG"]
        if self.registry.find(rid) is not None:
            return ["ERR EXISTS"]
        if self.registry.count() >= self.registry.max_racers:
            return ["ERR LIMIT"]
        self.journal.record("REGISTER " + rid, self.registry.snapshot())
        racer = create_racer(rid, crew, klass, stats[0], stats[1], stats[2])
        self.registry.add(racer)
        return ["OK REGISTER id=%s class=%s speed=%d handling=%d nitro=%d count=%d"
                % (rid, klass, racer.speed, racer.handling, racer.nitro, self.registry.count())]

    def tune(self, args):
        required = ("id", "stat", "delta")
        if missing(args, required) or reject_extra(args, required):
            return ["ERR ARG"]
        rid = parse_name(args["id"])
        stat = decode_choice(args["stat"], STATS)
        delta = parse_int(args["delta"], -20, 20)
        racer = self.registry.find(rid) if rid else None
        if stat is None or delta is None:
            return ["ERR ARG"]
        if racer is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("TUNE " + rid, self.registry.snapshot())
        value = clamp_stat(get_stat(racer, stat) + delta)
        set_stat(racer, stat, value)
        return ["OK TUNE id=%s stat=%s value=%d" % (rid, stat, value)]

    def run(self, args):
        required = ("id", "route", "traffic", "heat")
        if missing(args, required) or reject_extra(args, required):
            return ["ERR ARG"]
        rid = parse_name(args["id"])
        route = decode_choice(args["route"], ROUTES)
        traffic = parse_int(args["traffic"], 0, 10)
        heat = parse_int(args["heat"], 0, 10)
        racer = self.registry.find(rid) if rid else None
        if route is None or traffic is None or heat is None:
            return ["ERR ARG"]
        if racer is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("RUN " + rid, self.registry.snapshot())
        busted = busted_on(racer, route, traffic, heat)
        score = route_score(racer, route, traffic, heat)
        if busted:
            score = 0
        self.registry.record(racer, score, busted)
        racer.runs += 1
        racer.total += score
        if score > racer.best:
            racer.best = score
        racer.busts += busted
        racer.last_score = score
        return ["OK RUN id=%s route=%s score=%d busted=%d total=%d"
                % (rid, route, score, busted, racer.total)]

    def undo(self, args):
        if args:
            return ["ERR ARG"]
        label = self.journal.undo(self.registry)
        if label is None:
            return ["ERR EMPTY"]
        return ["OK UNDO action=%s count=%d" % (label, self.registry.count())]
