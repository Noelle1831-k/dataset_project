"""Command router and stdin -> stdout execution loop for the explorer."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(fleet, log, name, args):
    if name == "INIT":
        return mutations.op_init(fleet, log, args)
    if name == "VISIT":
        return mutations.op_visit(fleet, log, args)
    if name == "SCAN":
        return mutations.op_scan(fleet, log, args)
    if name == "REPAIR":
        return mutations.op_repair(fleet, log, args)
    if name == "UNDO":
        return history.op_undo(fleet, log, args)
    if name == "REPORT":
        return analytics.op_report(fleet, args)
    if name == "CATALOG":
        return query.op_catalog(fleet, args)
    if name == "RANK":
        return ranking.op_rank(fleet, args)
    if name == "STATS":
        return analytics.op_stats(fleet, args)
    return "ERR SYNTAX"


def run(lines):
    fleet = store.new_store()
    log = []
    for raw in lines:
        parsed = parser.parse_command(raw)
        if parsed is None:
            continue
        name, args = parsed
        if name == "QUIT":
            return
        result = dispatch(fleet, log, name, args)
        if result:
            print(result)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
