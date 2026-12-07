"""stdin/stdout router wiring all engine modules."""
import sys
import domain
import lexer
import metrics
import ops
import registry
import journal
import search


def handle(line, reg, engine, log):
    """Dispatch one protocol line, returning output lines and a stop flag."""
    command, args = lexer.parse_line(line)
    if command is None:
        return ["ERR " + args], False
    if command == "BLANK":
        return [], False
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "FOUND":
        return [engine.found(args)], False
    if command == "DEVELOP":
        return [engine.develop(args)], False
    if command == "RECRUIT":
        return [engine.recruit(args)], False
    if command == "MARCH":
        return [engine.march(args)], False
    if command == "STATUS":
        if "id" not in args:
            return ["ERR SYNTAX"], False
        k = reg.get(args["id"])
        return ([metrics.format_status(k)] if k else ["ERR NOTFOUND"]), False
    if command == "REPORT":
        sort = args.get("sort", "score")
        if sort not in search.SORTS:
            return ["ERR SORT"], False
        raw_limit = args.get("limit")
        if raw_limit is None:
            limit = 5
        else:
            limit = lexer.positive(args, "limit", 50)
            if limit is None:
                return ["ERR SYNTAX"], False
        return metrics.format_report(reg, sort, limit), False
    if command == "ROLLBACK":
        missing = lexer.require(args, ("steps",))
        if missing:
            return ["ERR " + missing], False
        steps = lexer.positive(args, "steps", 100)
        if steps is None:
            return ["ERR SYNTAX"], False
        state = log.undo(steps)
        if state is None:
            return ["ERR RANGE"], False
        reg.restore(state)
        return ["ROLLBACK steps=%d remaining=%d" % (steps, log.count())], False
    return ["ERR UNKNOWN"], False


def run():
    """Read the line protocol until EXIT, QUIT or EOF."""
    reg = registry.Registry()
    log = journal.Journal()
    engine = ops.OperationEngine(reg, log)
    for raw in sys.stdin:
        lines, stop = handle(raw, reg, engine, log)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
