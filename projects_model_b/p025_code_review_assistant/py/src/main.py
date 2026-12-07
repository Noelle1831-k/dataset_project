import sys

from lexer import only_keys, parse_int, parse_line, required
from metrics import render_inspect, render_summary, summarize
from ops import OperationEngine
from search import filter_issues, rank_files


def handle_report(engine, args):
    only_keys(args, {"mode", "top", "issue"})
    mode = required(args, "mode")
    if mode == "summary":
        if "top" in args or "issue" in args:
            raise ValueError("ARG")
        print(render_summary(summarize(engine.registry, engine.journal.revision)))
    elif mode == "leaderboard":
        if "issue" in args:
            raise ValueError("ARG")
        top = parse_int(args.get("top", "5"), 1, 100)
        rows = rank_files(engine.registry, top)
        for place, (risk, open_count, file_id) in enumerate(rows, 1):
            print(f"RANK {place} file={file_id} open={open_count} risk={risk}")
        print(f"END RANKS={len(rows)}")
    elif mode == "inspect":
        if "top" in args:
            raise ValueError("ARG")
        issue_id = required(args, "issue")
        print(render_inspect(engine.registry.get_issue(issue_id)))
    else:
        raise ValueError("ARG")


def dispatch(engine, command, args):
    if command == "REGISTER":
        lines = engine.register(args)
    elif command == "RAISE":
        lines = engine.raise_issue(args)
    elif command == "AMEND":
        lines = engine.amend(args)
    elif command == "REMOVE":
        lines = engine.remove(args)
    elif command == "ROLLBACK":
        lines = engine.rollback(args)
    elif command == "FILTER":
        found = filter_issues(engine.registry, args)
        for record in found:
            print(f"FIND issue={record.issue_id} file={record.file_id} rule={record.rule} severity={record.severity} line={record.line}")
        print(f"END FIND count={len(found)}")
        return True
    elif command == "REPORT":
        handle_report(engine, args)
        return True
    else:
        print("ERR COMMAND")
        return True
    for line in lines:
        print(line)
    return True


def run():
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            command, args = parse_line(line)
            if command in ("EXIT", "QUIT"):
                if args:
                    print("ERR ARG")
                    continue
                break
            dispatch(engine, command, args)
        except ValueError as error:
            print(f"ERR {error}")
    return 0


if __name__ == "__main__":
    sys.exit(run())
