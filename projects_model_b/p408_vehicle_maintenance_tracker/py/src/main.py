"""Table-driven command router and stdin/stdout protocol loop."""

import sys

from domain import (
    COST_MAX,
    INTERVAL_MAX,
    INTERVAL_MIN,
    MILEAGE_MAX,
    YEAR_MAX,
    YEAR_MIN,
    DomainError,
    due_status,
    normalize_type,
)
from journal import JournalLog
from lexer import (
    LexError,
    allow_keys,
    decode_int,
    decode_text,
    optional_int,
    optional_text,
    parse_line,
    require_keys,
)
from metrics import MetricsCalculator, render_rank, render_summary
from ops import OperationEngine
from registry import Repository
from search import (
    collect_costs,
    history_records,
    rank_leaderboard,
    select_report_vehicles,
    sorted_by_due,
)


def handle_due(args, engine):
    """Render one vehicle's alert or a fleet-wide urgency summary."""
    repository = engine.repository
    if "id" in args:
        require_keys(args, ("id",))
        vehicle_id = decode_text(args["id"], 1, 16)
        vehicle = repository.get(vehicle_id)
        if vehicle is None:
            raise DomainError("NOT_FOUND")
        remaining, status = engine.due_snapshot(vehicle)
        return [
            f"DUE id={vehicle.id} remaining={remaining} status={status} "
            f"due={vehicle.due} mileage={vehicle.mileage} "
            f"interval={vehicle.interval} services={vehicle.services} "
            f"cost={vehicle.cost}"
        ]
    allow_keys(args, ())
    lines = []
    counts = {"OVERDUE": 0, "SOON": 0, "OK": 0}
    for vehicle in sorted_by_due(repository.values(), engine):
        remaining, status = engine.due_snapshot(vehicle)
        counts[status] += 1
        lines.append(
            f"DUE id={vehicle.id} remaining={remaining} status={status} "
            f"due={vehicle.due} mileage={vehicle.mileage} "
            f"interval={vehicle.interval} services={vehicle.services} "
            f"cost={vehicle.cost}"
        )
    total = sum(counts.values())
    lines.append(
        f"DUE_SUMMARY total={total} overdue={counts['OVERDUE']} "
        f"soon={counts['SOON']} ok={counts['OK']}"
    )
    return lines


def handle_history(args, repository):
    """Render a vehicle's service history in newest-first sequence order."""
    vehicle_id_token = require_keys(args, ("id",))[0]
    vehicle_id = decode_text(vehicle_id_token, 1, 16)
    vehicle = repository.get(vehicle_id)
    if vehicle is None:
        raise DomainError("NOT_FOUND")
    lines = []
    for record in history_records(vehicle):
        lines.append(
            f"HISTORY id={vehicle.id} seq={record.seq} type={record.kind} "
            f"km={record.km} cost={record.cost}"
        )
    lines.append(f"HISTORY_END id={vehicle.id} records={vehicle.services} cost={vehicle.cost}")
    return lines


def handle_report(args, repository):
    """Filter the fleet and render integer rollups plus a top-K leaderboard."""
    allow_keys(args, ("year_min", "year_max", "type", "limit"))
    year_min = optional_int(args, "year_min", YEAR_MIN, YEAR_MAX, YEAR_MIN)
    year_max = optional_int(args, "year_max", YEAR_MIN, YEAR_MAX, YEAR_MAX)
    if year_min > year_max:
        raise DomainError("RANGE")
    kind = None
    if "type" in args:
        kind = normalize_type(args["type"])
    limit = optional_int(args, "limit", 1, 10, 3)
    selected = select_report_vehicles(repository.values(), year_min, year_max, kind)
    costs = collect_costs(selected, kind)
    calculator = MetricsCalculator(costs)
    lines = [render_summary(calculator.summary(len(selected)))]
    for position, row in enumerate(rank_leaderboard(selected, kind, limit), start=1):
        lines.append(render_rank(position, row))
    return lines


def handle_rollback(args, journal, repository):
    """Validate and replay a complete multi-step rollback request."""
    steps_token = require_keys(args, ("steps",))[0]
    steps = decode_int(steps_token, 1, 100)
    reverted = journal.rollback(steps, repository)
    return [
        f"OK ROLLBACK steps={steps} reverted={reverted} depth={journal.depth()}"
    ]


def dispatch(command, args, engine, journal, repository):
    """Route one parsed command and return output lines plus stop flag."""
    if command in ("EXIT", "QUIT"):
        allow_keys(args, ())
        return [], True
    if command == "REGISTER":
        return [engine.register(args)], False
    if command == "SERVICE":
        return [engine.service(args)], False
    if command == "DUE":
        return handle_due(args, engine), False
    if command == "HISTORY":
        return handle_history(args, repository), False
    if command == "REPORT":
        return handle_report(args, repository), False
    if command == "ROLLBACK":
        return handle_rollback(args, journal, repository), False
    raise LexError("SYNTAX")


def main():
    """Run the deterministic stdin-to-stdout maintenance protocol."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw_line in sys.stdin:
        try:
            parsed = parse_line(raw_line)
            if parsed is None:
                continue
            lines, stop = dispatch(parsed[0], parsed[1], engine, journal, repository)
            for line in lines:
                print(line)
            if stop:
                return 0
        except (LexError, DomainError) as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
