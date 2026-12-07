"""Table-driven stdin/stdout command router for the doodle engine."""

import sys

from domain import MAX_DIM, MAX_Z, valid_id
from journal import JournalLog
from lexer import LexError, int_field, parse_line, reject_extra, require_fields, text_field
from metrics import MetricsCalculator
from ops import OpsError, OperationEngine
import search
from registry import Registry


def _layer_id(fields):
    value = text_field(fields, "id")
    if not valid_id(value):
        raise LexError("ARG")
    return value


def dispatch(engine, journal, command, fields):
    """Execute one command and return output lines; an empty list means continue."""
    if command in ("EXIT", "QUIT"):
        if fields:
            raise LexError("SYNTAX")
        return [], True
    if command == "CREATE":
        require_fields(fields, ("id", "w", "h"))
        reject_extra(fields, ("id", "w", "h"))
        return [engine.create(_layer_id(fields), int_field(fields, "w", 1, MAX_DIM),
                              int_field(fields, "h", 1, MAX_DIM))], False
    if command == "STROKE":
        require_fields(fields, ("id", "x", "y", "size", "opacity"))
        reject_extra(fields, ("id", "x", "y", "size", "opacity"))
        return [engine.stroke(_layer_id(fields), int_field(fields, "x", 0, 255),
                              int_field(fields, "y", 0, 255), int_field(fields, "size", 1, 31),
                              int_field(fields, "opacity", 0, 100))], False
    if command == "ERASE":
        require_fields(fields, ("id", "x", "y", "size"))
        reject_extra(fields, ("id", "x", "y", "size"))
        return [engine.erase(_layer_id(fields), int_field(fields, "x", 0, 255),
                             int_field(fields, "y", 0, 255),
                             int_field(fields, "size", 1, 31))], False
    if command == "REORDER":
        require_fields(fields, ("id", "z"))
        reject_extra(fields, ("id", "z"))
        return [engine.reorder(_layer_id(fields), int_field(fields, "z", 0, MAX_Z))], False
    if command == "FILTER":
        reject_extra(fields, ("id", "min", "max", "z", "sort", "order", "limit"))
        minimum = int_field(fields, "min", 0, 1000000000) if "min" in fields else 0
        maximum = int_field(fields, "max", 0, 1000000000) if "max" in fields else 1000000000
        z_value = int_field(fields, "z", 0, MAX_Z) if "z" in fields else None
        id_value = _layer_id(fields) if "id" in fields else None
        sort_key = fields.get("sort", "id")
        order = fields.get("order", "asc")
        if sort_key not in ("id", "z", "coverage") or order not in ("asc", "desc"):
            raise LexError("ARG")
        limit = int_field(fields, "limit", 1, 50) if "limit" in fields else 50
        return search.filter_layers(engine.registry, minimum, maximum, z_value, id_value,
                                    sort_key, order == "desc", limit), False
    if command == "REPORT":
        reject_extra(fields, ("top",))
        top_count = int_field(fields, "top", 1, 10) if "top" in fields else 3
        return MetricsCalculator(engine.registry).render(top_count), False
    if command == "ROLLBACK":
        require_fields(fields, ("steps",))
        reject_extra(fields, ("steps",))
        steps = int_field(fields, "steps", 1, 64)
        replayed = journal.rollback(engine.registry, steps)
        if replayed is None:
            raise OpsError("EMPTY")
        return ["OK ROLLBACK steps=%d layers=%d" % (replayed, engine.registry.count())], False
    raise LexError("SYNTAX")


def main():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, fields = parsed
            lines, stop = dispatch(engine, journal, command, fields)
            for line in lines:
                print(line)
            if stop:
                break
        except (LexError, OpsError) as error:
            print("ERR %s" % error.code)


if __name__ == "__main__":
    main()
