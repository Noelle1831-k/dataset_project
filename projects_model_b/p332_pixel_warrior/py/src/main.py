"""Table-driven command router and stdin -> stdout engine loop."""

import sys
import lexer
import search
from metrics import render_report
from ops import OperationEngine

COMMANDS = ("INIT", "ENGAGE", "UPGRADE", "ROLLBACK", "FILTER", "REPORT", "EXIT")
FILTER_KEYS = ("min_hp", "status", "sort", "limit")


def handle_filter(engine, args):
    """Validate FILTER, then emit the count header and rows."""
    if engine.state is None:
        return ["ERR NO_RUN"]
    if not lexer.exactly(args, (), FILTER_KEYS):
        return ["ERR BAD_ARG"]
    spec = search.parse_filter(args)
    if spec is None:
        return ["ERR BAD_ARG"]
    picked = search.select(engine.registry, spec)
    lines = ["FILTER count=%d" % len(picked)]
    for enemy in picked:
        lines.append("ENEMY id=%d name=%s hp=%d max=%d def=%d alive=%d dmg=%d"
                     % (enemy["id"], enemy["name"], enemy["hp"], enemy["max_hp"],
                        enemy["def"], 1 if enemy["alive"] else 0, enemy["damage"]))
    return lines


def handle_report(engine, args):
    """REPORT takes no arguments and renders rollups plus top three."""
    if engine.state is None:
        return ["ERR NO_RUN"]
    if args:
        return ["ERR BAD_ARG"]
    ranked = search.leaderboard(engine.registry, 3)
    return render_report(engine.state, engine.registry, ranked)


def dispatch(engine, cmd, args):
    """Map a command word to its handler table entry."""
    if cmd == "INIT":
        return engine.handle_init(args)
    if cmd == "ENGAGE":
        return engine.handle_engage(args)
    if cmd == "UPGRADE":
        return engine.handle_upgrade(args)
    if cmd == "ROLLBACK":
        return engine.handle_rollback(args)
    if cmd == "FILTER":
        return handle_filter(engine, args)
    if cmd == "REPORT":
        return handle_report(engine, args)
    return ["ERR UNKNOWN_CMD"]


def main():
    """Read lines until EOF, emitting one canonical block per command."""
    engine = OperationEngine()
    while True:
        raw = sys.stdin.readline()
        if not raw:
            break
        line = raw.strip()
        if not line:
            continue
        cmd, args, err = lexer.split_command(line)
        if err is not None:
            print("ERR BAD_SYNTAX")
            continue
        if cmd in ("EXIT", "QUIT"):
            state = engine.state
            score = state["score"] if state is not None else 0
            kills = state["kills"] if state is not None else 0
            print("BYE score=%d kills=%d" % (score, kills))
            break
        for out in dispatch(engine, cmd, args):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
