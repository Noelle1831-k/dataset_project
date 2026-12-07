"""Line-oriented table router and stdin/stdout session loop."""

import sys

from domain import LEVEL_MAX, LEVEL_MIN, STEP_MAX, TOP_MAX, TOP_MIN
from lexer import LexError, decode_int, optional_int, parse_line, require_params, text_param
from metrics import calculate, format_entry, format_filter, format_report
from ops import OperationEngine
from search import filter_entries


def handle(engine, command, params):
    """Dispatch one command and return (output lines, stop flag)."""
    if command in ("exit", "quit"):
        require_params(params, (), ())
        return [], True
    if command == "init":
        require_params(params, ("level", "mode"), ("level", "mode"))
        level = decode_int(params["level"], LEVEL_MIN, LEVEL_MAX)
        mode = text_param(params, "mode", ("asc", "desc"))
        result = engine.init(level, mode)
        if not result["ok"]:
            return ["ERR " + result["code"]], False
        line = f"OK INIT level={result['level']} mode={result['mode']} target={result['target']}"
        return [line], False
    if command == "add":
        require_params(params, ("value",), ("value",))
        value = decode_int(params["value"], -9999, 9999)
        result = engine.add(value)
        if not result["ok"]:
            return ["ERR " + result["code"]], False
        line = f"OK ADD id={result['id']} value={result['value']} count={result['count']}"
        return [line], False
    if command == "step":
        require_params(params, ("n",), ())
        count = optional_int(params, "n", 1, STEP_MAX, 1)
        result = engine.step(count)
        if not result["ok"]:
            return ["ERR " + result["code"]], False
        line = (
            f"OK STEP n={result['n']} pass={result['passes']} count={result['count']} "
            f"match={result['match']} sum={result['sum']}"
        )
        return [line], False
    if command == "undo":
        require_params(params, ("n",), ())
        count = optional_int(params, "n", 1, STEP_MAX, 1)
        result = engine.undo(count)
        if not result["ok"]:
            return ["ERR " + result["code"]], False
        line = (
            f"OK UNDO n={result['n']} count={result['count']} pass={result['passes']} "
            f"revision={result['revision']}"
        )
        return [line], False
    if command == "filter":
        return handle_filter(engine, params)
    if command == "report":
        return handle_report(engine, params)
    return ["ERR SYNTAX"], False


def handle_filter(engine, params):
    """Validate FILTER options, scan the registry, and render clue lines."""
    require_params(params, ("min", "max", "parity", "order", "top"), ())
    if not engine.initialized:
        return ["ERR STATE"], False
    minimum = optional_int(params, "min", -999999, 999999, -999999)
    maximum = optional_int(params, "max", -999999, 999999, 999999)
    if minimum > maximum:
        return ["ERR BOUNDS"], False
    parity = text_param(params, "parity", ("any", "even", "odd"), "any")
    order = text_param(params, "order", ("asc", "desc"), "asc")
    top = optional_int(params, "top", TOP_MIN, TOP_MAX, 0)
    selected, total, requested = filter_entries(
        engine.registry.items, minimum, maximum, parity, order, top
    )
    lines = [format_entry(entry) for entry in selected]
    lines.append(format_filter(len(selected), total, requested))
    return lines, False


def handle_report(engine, params):
    """Render an optional state listing followed by integer statistics."""
    require_params(params, ("detail",), ())
    if not engine.initialized:
        return ["ERR STATE"], False
    detail = optional_int(params, "detail", 0, 1, 0)
    stats = calculate(engine.registry.values(), engine.target)
    lines = []
    if detail == 1:
        lines.extend(format_entry(entry) for entry in engine.registry.items)
    alert = engine.alert_for(stats["match"], stats["count"])
    lines.append(format_report(stats, engine.target, engine.passes, engine.revision, alert))
    return lines, False


def run():
    """Read commands until EXIT, QUIT or EOF; never raise on bad input."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, params = parsed
            lines, stop = handle(engine, command, params)
            for line in lines:
                print(line)
            if stop:
                break
        except (LexError, ValueError) as error:
            code = getattr(error, "code", "BOUNDS")
            print("ERR " + code)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
