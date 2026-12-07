"""Command router and stdin-to-stdout protocol loop."""

import sys

import domain
import metrics
import search
from journal import JournalLog
from lexer import parse_bounded, parse_enum, parse_id, parse_int, reject_unknown, tokenize
from ops import OperationEngine
from registry import Registry


def handle_register(engine, pairs):
    return engine.register(pairs)


def handle_update(engine, pairs):
    return engine.update(pairs)


def handle_remove(engine, pairs):
    return engine.remove(pairs)


def handle_filter(engine, pairs):
    if reject_unknown(pairs, ("kind", "status", "min_risk", "max_risk")) is not None:
        return None, "FIELD"
    kind = None
    status = None
    minimum = None
    maximum = None
    if "kind" in pairs:
        kind = domain.normalize_kind(pairs["kind"])
        if kind is None:
            return None, "VALUE"
    if "status" in pairs:
        status, error = parse_enum(pairs["status"], domain.STATUSES)
        if error is not None:
            return None, error
    for key in ("min_risk", "max_risk"):
        if key in pairs:
            value = None
            error = None
            value, error = parse_int(pairs[key])
            if error is not None:
                return None, error
            if value < 0 or value > 10000:
                return None, "RANGE"
            if key == "min_risk":
                minimum = value
            else:
                maximum = value
    if minimum is not None and maximum is not None and minimum > maximum:
        return None, "RANGE"
    matches = search.filter_assets(engine.registry, kind, status, minimum, maximum)
    lines = ["FILTER count={}".format(len(matches))]
    for asset in matches:
        lines.append(metrics.format_asset(asset))
    return lines, None


def handle_leaderboard(engine, pairs):
    if reject_unknown(pairs, ("k",)) is not None:
        return None, "FIELD"
    limit, error = parse_bounded(pairs, "k", 1, 10, 3)
    if error is not None:
        return None, error
    if engine.registry.size() == 0:
        return None, "EMPTY"
    ranked = search.leaderboard_assets(engine.registry, limit)
    lines = ["LEADERBOARD k={}".format(limit)]
    rank = 1
    for asset in ranked:
        lines.append(metrics.format_rank(rank, asset))
        rank += 1
    return lines, None


def handle_report(engine, pairs):
    if reject_unknown(pairs, ("id",)) is not None:
        return None, "FIELD"
    if "id" not in pairs:
        return [metrics.format_summary(metrics.summary(engine.registry))], None
    asset_id, error = parse_id(pairs["id"])
    if error is not None:
        return None, error
    asset = engine.registry.get(asset_id)
    if asset is None:
        return None, "NOTFOUND"
    return [metrics.format_report(asset)], None


def handle_rollback(engine, pairs):
    return engine.rollback(pairs)


ROUTES = {
    "REGISTER": handle_register,
    "UPDATE": handle_update,
    "REMOVE": handle_remove,
    "FILTER": handle_filter,
    "LEADERBOARD": handle_leaderboard,
    "REPORT": handle_report,
    "ROLLBACK": handle_rollback,
}


def dispatch(command, pairs, engine):
    handler = ROUTES.get(command)
    if handler is None:
        return None, "CMD"
    return handler(engine, pairs)


def run(stream):
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in stream:
        line = raw_line.strip()
        if not line:
            continue
        parsed, error = tokenize(line)
        if error is not None:
            print("ERR " + error)
            continue
        command, pairs = parsed
        if command in ("EXIT", "QUIT"):
            if pairs:
                print("ERR FIELD")
                continue
            return 0
        try:
            lines, error = dispatch(command, pairs, engine)
        except Exception:
            lines, error = None, "INTERNAL"
        if error is not None:
            print("ERR " + error)
            continue
        for output in lines:
            print(output)
    return 0


def main():
    raise SystemExit(run(sys.stdin))


if __name__ == "__main__":
    main()
