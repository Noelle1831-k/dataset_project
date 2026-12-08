"""Command router and stdin -> stdout loop for the campaign engine."""

import sys

import lexer
import registry
import journal
import ops
import search
import metrics


def build_engine():
    """Compose the repository, journal and operation engine."""
    return ops.OperationEngine(registry.Registry(), journal.JournalLog())


def resolve_leaderboard(engine, args):
    """Validate filters and emit the top-K leaderboard."""
    if not engine.registry.ready():
        return ["ERR STATE"]
    stray = lexer.reject_unknown(args, {"k", "min_score", "max_heat"})
    if stray is not None:
        return ["ERR SYNTAX " + stray]
    ok, k, code = lexer.require_int(args, "k", 1, 32)
    if not ok:
        return [code]
    min_score = 0
    if "min_score" in args:
        ok, min_score, code = lexer.require_int(args, "min_score", 0, 999999)
        if not ok:
            return [code]
    max_heat = 99
    if "max_heat" in args:
        ok, max_heat, code = lexer.require_int(args, "max_heat", 0, 99)
        if not ok:
            return [code]
    return search.render_ranked(engine.registry.all(), k, min_score, max_heat)


def resolve_report(engine, args):
    """Emit either one vigilante record or the campaign rollup."""
    if not engine.registry.ready():
        return ["ERR STATE"]
    stray = lexer.reject_unknown(args, {"id"})
    if stray is not None:
        return ["ERR SYNTAX " + stray]
    if "id" not in args:
        return metrics.render_rollup(engine.registry)
    ok, vid, code = lexer.require_id(args)
    if not ok:
        return [code]
    vig = engine.registry.get(vid)
    if vig is None:
        return ["ERR NOTFOUND " + vid]
    return metrics.render_individual(vig)


def dispatch(engine, parsed):
    """Route one parsed line; returns (lines, stop)."""
    command = parsed.command
    if command in ("EXIT", "QUIT"):
        camp = engine.registry.campaign
        turn = camp.turn if camp is not None else 0
        return (["BYE vigilantes=%d turn=%d" % (engine.registry.count(), turn)], True)
    if command == "INIT":
        return (engine.handle_init(parsed.args), False)
    if command == "RECRUIT":
        return (engine.handle_recruit(parsed.args), False)
    if command == "DEPLOY":
        return (engine.handle_deploy(parsed.args), False)
    if command == "UPGRADE":
        return (engine.handle_upgrade(parsed.args), False)
    if command == "ROLLBACK":
        return (engine.handle_rollback(parsed.args), False)
    if command == "LEADERBOARD":
        return (resolve_leaderboard(engine, parsed.args), False)
    if command == "REPORT":
        return (resolve_report(engine, parsed.args), False)
    return (["ERR UNKNOWN " + command], False)


def run_stream(source):
    """Consume protocol lines, printing each response immediately."""
    engine = build_engine()
    for raw in source:
        parsed = lexer.parse_line(raw)
        if not parsed.ok:
            if parsed.code:
                print(parsed.code)
            continue
        lines, stop = dispatch(engine, parsed)
        for line in lines:
            print(line)
        if stop:
            return


def main():
    """Entry point reading the whole of stdin."""
    run_stream(sys.stdin.read().splitlines())
    return 0


if __name__ == "__main__":
    sys.exit(main())
