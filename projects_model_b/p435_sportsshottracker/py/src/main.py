"""Command table router and stdin -> stdout engine loop."""

import sys

from domain import SPORTS
from journal import JournalLog
from lexer import LexError, check_keys, decode_choice, decode_id, decode_int, optional, tokenize
from metrics import format_leaderboard, format_report, format_update, summarize
from ops import OperationEngine, need
from registry import Registry
from search import FILTER_KEYS, METRICS, parse_filters, rank_athletes, select


def cmd_register(engine, args):
    """Handle REGISTER and echo the created athlete."""
    payload = engine.register(args)
    return ["OK REGISTER id={} name={} sport={}".format(payload["id"], payload["name"], payload["sport"])]


def cmd_log(engine, args):
    """Handle LOG and echo the stored attempt."""
    payload = engine.log(args)
    return ["OK LOG shot={} athlete={} dist={} outcome={}".format(
        payload["shot"], payload["athlete"], payload["dist"], payload["outcome"])]


def cmd_update(engine, args):
    """Handle UPDATE through the shared formatter."""
    return [format_update(engine.update(args))]


def cmd_remove(engine, args):
    """Handle REMOVE and echo the freed shot id."""
    payload = engine.remove(args)
    return ["OK REMOVE shot={} athlete={}".format(payload["shot"], payload["athlete"])]


def cmd_rollback(engine, args):
    """Handle ROLLBACK with post-restore aggregate counts."""
    payload = engine.rollback(args)
    return ["OK ROLLBACK steps={} shots={} athletes={}".format(
        payload["steps"], payload["shots"], payload["athletes"])]


def cmd_report(engine, args):
    """Handle filtered REPORT rollups for one athlete."""
    check_keys(args, ("athlete",) + FILTER_KEYS)
    athlete_id = decode_id(need(args, "athlete"))
    athlete = engine.registry.get_athlete(athlete_id)
    if athlete is None:
        raise LexError("NO_ATHLETE")
    filters = parse_filters({key: value for key, value in args.items() if key != "athlete"})
    shots = select(engine.registry.shots_for(athlete_id), filters)
    stats = summarize(shots)
    return [format_report(athlete, stats, engine.alert_for(athlete_id))]


def cmd_leaderboard(engine, args):
    """Handle LEADERBOARD ranking over the optional sport pool."""
    check_keys(args, ("metric", "top", "sport"))
    metric = decode_choice(need(args, "metric"), METRICS)
    top = decode_int(optional(args, "top") or "3", 1, 50)
    sport = optional(args, "sport")
    if sport is not None:
        sport = decode_choice(sport, SPORTS)
    entries = []
    for athlete in engine.registry.athletes.values():
        if sport is not None and athlete.sport != sport:
            continue
        shots = engine.registry.shots_for(athlete.athlete_id)
        if not shots:
            continue
        made = sum(1 for shot in shots if shot.outcome == "made")
        attempts = len(shots)
        entries.append({
            "athlete_id": athlete.athlete_id,
            "name": athlete.name,
            "sport": athlete.sport,
            "attempts": attempts,
            "made": made,
            "acc_bps": made * 10000 // attempts,
        })
    ranked = rank_athletes(entries, metric)[:top]
    return format_leaderboard(metric, ranked)


ROUTES = {
    "REGISTER": cmd_register,
    "LOG": cmd_log,
    "UPDATE": cmd_update,
    "REMOVE": cmd_remove,
    "ROLLBACK": cmd_rollback,
    "REPORT": cmd_report,
    "LEADERBOARD": cmd_leaderboard,
}


class Session:
    """One engine instance owning the registry, journal and operations."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def handle(self, line):
        """Decode and route one line, returning output lines and a stop flag."""
        if not line.strip():
            return [], False
        try:
            command, args = tokenize(line)
        except LexError as err:
            return ["ERR " + err.code], False
        if command in ("EXIT", "QUIT"):
            return [], True
        handler = ROUTES.get(command)
        if handler is None:
            return ["ERR UNKNOWN_CMD"], False
        try:
            return handler(self.engine, args), False
        except LexError as err:
            return ["ERR " + err.code], False


def main():
    """Read commands until EOF or EXIT, always returning status 0."""
    session = Session()
    stop = False
    for raw in sys.stdin:
        lines, stop = session.handle(raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
