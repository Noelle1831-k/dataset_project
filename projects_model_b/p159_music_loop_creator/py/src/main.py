"""Stdin-to-stdout command loop for the symbolic Music Loop Creator."""
import sys

from domain import INSTRUMENTS
from journal import JournalLog
from lexer import RuleError, parse_int, parse_line, require
from metrics import aggregate, detail, render_filter
from ops import OperationEngine
from registry import Registry
from search import select


def parse_define(engine, fields):
    """Decode and apply a DEFINE command."""
    require(fields, ("id", "instrument", "tempo", "steps"))
    tempo = parse_int(fields["tempo"], 40, 240)
    steps = parse_int(fields["steps"], 4, 64)
    return engine.define(fields["id"], fields["instrument"], tempo, steps)


def parse_place(engine, fields):
    """Decode and apply a PLACE command."""
    require(fields, ("id", "step", "note", "vel"))
    step = parse_int(fields["step"], 0, 63)
    note = parse_int(fields["note"], 0, 127)
    vel = parse_int(fields["vel"], 1, 127)
    return engine.place(fields["id"], step, note, vel)


def parse_clear(engine, fields):
    """Decode and apply a CLEAR command."""
    require(fields, ("id", "step"))
    step = parse_int(fields["step"], 0, 63)
    return engine.clear(fields["id"], step)


def parse_update(engine, fields):
    """Decode optional tempo and length fields for UPDATE."""
    require(fields, ("id",), ("tempo", "steps"))
    if "tempo" not in fields and "steps" not in fields:
        raise RuleError("ARG")
    tempo = parse_int(fields["tempo"], 40, 240) if "tempo" in fields else None
    steps = parse_int(fields["steps"], 4, 64) if "steps" in fields else None
    return engine.update(fields["id"], tempo, steps)


def parse_filter(registry, fields):
    """Decode FILTER options and render the selected leaderboard."""
    require(fields, (), ("instrument", "tempo_min", "tempo_max", "sort", "top"))
    instrument = fields.get("instrument", "all")
    if instrument != "all" and instrument not in INSTRUMENTS:
        raise RuleError("ARG")
    tempo_min = parse_int(fields.get("tempo_min", "40"), 0, 1000)
    tempo_max = parse_int(fields.get("tempo_max", "240"), 0, 1000)
    if tempo_min > tempo_max:
        raise RuleError("ARG")
    sort_mode = fields.get("sort", "id")
    if sort_mode not in ("id", "tempo", "density", "energy", "hits"):
        raise RuleError("ARG")
    top = parse_int(fields.get("top", "100"), 0, 100)
    return render_filter(select(registry, instrument, tempo_min, tempo_max,
                                sort_mode, top))


def dispatch(command, fields, registry, engine, journal):
    """Route one command and return output text; journaling mutating success."""
    if command == "DEFINE":
        line = parse_define(engine, fields)
        journal.record(registry)
        return line
    if command == "PLACE":
        line = parse_place(engine, fields)
        journal.record(registry)
        return line
    if command == "CLEAR":
        line = parse_clear(engine, fields)
        journal.record(registry)
        return line
    if command == "UPDATE":
        line = parse_update(engine, fields)
        journal.record(registry)
        return line
    if command == "FILTER":
        return parse_filter(registry, fields)
    if command == "REPORT":
        require(fields, (), ("id",))
        if "id" in fields:
            return detail(registry.get(fields["id"]))
        return aggregate(registry)
    if command == "ROLLBACK":
        require(fields, ("n",))
        count = parse_int(fields["n"], 1, 10000)
        depth = journal.rollback(registry, count)
        return f"OK ROLLBACK n={count} depth={depth}"
    raise RuleError("UNKNOWN_CMD")


def run():
    """Consume protocol lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry)
    for line in sys.stdin:
        if not line.strip():
            continue
        try:
            parsed = parse_line(line)
            if parsed.command in ("EXIT", "QUIT"):
                if parsed.values:
                    raise RuleError("SYNTAX")
                return 0
            text = dispatch(parsed.command, parsed.values, registry, engine, journal)
            print(text)
        except RuleError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
