"""Table-driven command router and stdin-to-stdout campaign loop."""
import sys

import journal
import lexer
import metrics
import ops
import registry
import search


def build_handlers(engine):
    """Bind command names to operation methods for a crisp dispatch table."""
    def run_filter(fields):
        rows, err = search.filter_regions(engine.registry, fields)
        return err if err else search.filter_lines(rows)

    def run_report(fields):
        if not fields and not engine.ready:
            return "ERR NO_INIT"
        if not engine.ready:
            return "ERR NO_INIT"
        return metrics.report_lines(engine.registry, engine.empire)

    return {
        "INIT": engine.init,
        "MARCH": engine.march,
        "RECRUIT": engine.recruit,
        "ROLLBACK": engine.rollback,
        "FILTER": run_filter,
        "REPORT": run_report,
    }


def run_line(line, handlers):
    """Execute one non-blank input line and return zero or more output lines."""
    command, fields, err = lexer.decode_line(line)
    if err:
        return [metrics.error_line(err)]
    if fields is None:
        return [metrics.error_line("ERR CMD")]
    handler = handlers.get(command)
    if handler is None:
        return [metrics.error_line("ERR CMD")]
    result = handler(fields)
    if result is None:
        return ["ERR INTERNAL"]
    if isinstance(result, str):
        return [result if result.startswith("ERR ") else result]
    return result


def main():
    """Consume stdin until EOF/EXIT and always terminate with status zero."""
    store = registry.TerritoryRegistry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(store, log)
    handlers = build_handlers(engine)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.split()[0].upper() in lexer.STOP_WORDS:
            return 0
        try:
            for rendered in run_line(line, handlers):
                print(rendered)
        except (ValueError, KeyError, OverflowError, IndexError):
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(main())
