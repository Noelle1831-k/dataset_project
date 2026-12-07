"""Command router for the City Mapper stdin-to-stdout protocol."""
import sys

import lexer
import metrics
import registry
import journal
import ops
import search
from domain import CityError

COMMON_ROUTE = {"entity", "id", "from", "to", "mode", "minutes", "distance",
                "fare", "emission", "traffic"}
STATION_KEYS = {"entity", "id", "zone", "hub"}
FILTER_KEYS = {"id", "mode", "from", "to", "status", "min_minutes",
               "max_minutes", "min_fare", "max_fare", "sort", "order", "limit"}
REPORT_KEYS = FILTER_KEYS | {"scope"}


def decode_int_fields(fields, names):
    for name in names:
        if name in fields:
            fields[name] = lexer.decode_int(fields, name, required=False)
    return fields


def handle(command, params, engine):
    """Dispatch one parsed command and return output lines or None to stop."""
    if command in ("EXIT", "QUIT"):
        lexer.ensure_keys(params, set())
        return None
    if command == "REGISTER":
        if params.get("entity") == "station":
            lexer.ensure_keys(params, STATION_KEYS)
            decode_int_fields(params, ("zone", "hub"))
        elif params.get("entity") == "route":
            lexer.ensure_keys(params, COMMON_ROUTE)
            decode_int_fields(params, ("minutes", "distance", "fare", "emission", "traffic"))
        else:
            raise CityError("ARG")
        return engine.register(params)
    if command == "UPDATE":
        lexer.ensure_keys(params, {"id", "minutes", "traffic", "status", "fare", "distance", "emission"})
        decode_int_fields(params, ("minutes", "traffic", "fare", "distance", "emission"))
        return engine.update(params)
    if command == "REMOVE":
        lexer.ensure_keys(params, {"id"})
        return engine.remove(params)
    if command == "PLAN":
        lexer.ensure_keys(params, {"from", "to", "preference"})
        return engine.plan(params)
    if command == "ROLLBACK":
        lexer.ensure_keys(params, {"steps"})
        decode_int_fields(params, ("steps",))
        return engine.rollback(params)
    if command == "FILTER":
        lexer.ensure_keys(params, FILTER_KEYS)
        decode_int_fields(params, ("min_minutes", "max_minutes", "min_fare", "max_fare", "limit"))
        query = search.RouteQuery(params)
        return metrics.format_filter(search.select_routes(engine.registry.all_routes(), query))
    if command == "REPORT":
        lexer.ensure_keys(params, REPORT_KEYS)
        if params.get("scope", "network") != "network":
            raise CityError("ARG")
        decode_int_fields(params, ("min_minutes", "max_minutes", "min_fare", "max_fare", "limit"))
        query = search.RouteQuery(params)
        chosen = search.select_routes(engine.registry.all_routes(), query)
        stats = metrics.summarize(len(engine.registry.all_stations()), chosen)
        return [metrics.format_report(stats)]
    raise CityError("UNKNOWN_CMD")


def run():
    """Read lines until EOF and emit exactly one result set per command."""
    store = registry.Registry()
    history = journal.JournalLog()
    engine = ops.OperationEngine(store, history)
    for raw in sys.stdin:
        try:
            parsed = lexer.parse_line(raw)
            if parsed is None:
                continue
            command, params = parsed
            result = handle(command, params, engine)
            if result is None:
                return 0
            for line in result:
                print(line)
        except CityError as error:
            print("ERR " + error.code)
            continue
        except (ValueError, TypeError):
            print("ERR ARG")
            continue
    return 0


if __name__ == "__main__":
    sys.exit(run())
