"""CLI command table and stdin-to-stdout event loop."""

import lexer
import metrics
import ops
import registry
import search
import journal


def dispatch(command, args, engine, reg):
    if command == "REGISTER":
        return engine.register(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "FILTER":
        return search.filter_expressions(reg, args)
    if command == "LEADERBOARD":
        return search.leaderboard(reg, args)
    if command == "REPORT":
        return metrics.report(reg, args)
    return ["ERR CMD"]


def run():
    reg = registry.Registry()
    engine = ops.OperationEngine(reg, journal.Journal())
    for raw in __import__("sys").stdin:
        if not raw.strip():
            continue
        command, err, args = lexer.parse_line(raw)
        if err:
            print("ERR " + err)
            continue
        if command in ("EXIT", "QUIT"):
            if args:
                print("ERR ARG")
                continue
            break
        try:
            lines = dispatch(command, args, engine, reg)
        except Exception:
            lines = ["ERR STATE"]
        for line in lines:
            print(line)


if __name__ == "__main__":
    run()
