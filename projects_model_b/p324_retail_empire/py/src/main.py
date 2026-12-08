"""Table router and stdin-to-stdout loop for Retail Empire."""
import sys

import journal
import metrics
import ops
import search
from lexer import parse_line, parse_int
from registry import Registry

MUTATIONS = {"OPEN", "BUY", "PRICE", "CAMPAIGN", "STEP"}


def handle_report(reg, args):
    """Route REPORT subcommands to search/metrics renderers."""
    if not args:
        return ["ERR ARG"]
    mode = args[0].upper()
    if mode == "ALL" and len(args) == 1:
        return search.all_report(reg)
    if mode == "STATS" and len(args) == 1:
        return [metrics.stats_line(reg)]
    if mode == "STORE" and len(args) == 2:
        store = reg.find(args[1])
        if store is None:
            return ["ERR NOT_FOUND"]
        return [metrics.store_line(store)] + search.inventory_lines(store)
    if mode == "REGION" and len(args) == 2:
        return search.region_report(reg, args[1])
    if mode == "RANK" and len(args) in (1, 2):
        limit = 3
        if len(args) == 2:
            limit = parse_int(args[1], 1, 20)
            if limit is None:
                return ["ERR ARG"]
        return search.rank_report(reg, limit)
    return ["ERR ARG"]


def handle_undo(reg, log, args):
    """Validate rollback request, pop history and replay retained state."""
    if len(args) > 1:
        return ["ERR ARG"]
    count = 1
    if len(args) == 1:
        count = parse_int(args[0], 1, 100)
        if count is None:
            return ["ERR ARG"]
    if log.size() == 0:
        return ["ERR EMPTY"]
    if count > log.size():
        return ["ERR RANGE"]
    retained = log.rollback(count)
    if retained is None:
        return ["ERR STATE"]
    log.restore(reg)
    return ["OK UNDO REMOVED=%d HISTORY=%d" % (count, log.size())]


def route(reg, log, line):
    """Handle one input line and return (lines, should_stop)."""
    parsed = parse_line(line)
    if parsed is None:
        return [], False
    if isinstance(parsed, tuple):
        return ["ERR " + parsed[1]], False
    if parsed.cmd in ("EXIT", "QUIT"):
        if parsed.args:
            return ["ERR ARG"], False
        return [], True
    if parsed.cmd in MUTATIONS:
        ok, code, text = ops.apply_mutation(reg, parsed, log, True)
        if ok:
            log.capture(reg)
            return [text], False
        return ["ERR " + code], False
    if parsed.cmd == "UNDO":
        return handle_undo(reg, log, parsed.args), False
    if parsed.cmd == "REPORT":
        return handle_report(reg, parsed.args), False
    return ["ERR STATE"], False


def main():
    """Run until EOF or an explicit exit command."""
    reg = Registry()
    log = journal.JournalLog()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = route(reg, log, line)
        except Exception:
            lines, stop = ["ERR STATE"], False
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
