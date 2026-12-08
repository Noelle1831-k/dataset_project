"""Table-driven stdin/stdout router for the Video Stitcher engine."""
import sys
from lexer import Args, tokenize, parse_args, bounded
from registry import Repository
from journal import JournalLog
from ops import OperationEngine
import search

def route(engine, journal, repo, command, args):
    """Return output text; mutations delegate to the operation engine."""
    if command == "REGISTER":
        return engine.register(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "STITCH":
        return engine.stitch(args)
    if command == "INSPECT":
        return engine.inspect(args)
    if command == "QUERY":
        return search.query(repo, args)
    if command == "ROLLBACK":
        if not args.only({"steps"}) or not args.has("steps"):
            return "ERR SYNTAX"
        steps = bounded(args.get("steps"), 1, 256)
        if steps is None:
            return "ERR ARG"
        message, error = journal.rollback(repo, steps)
        return message if error is None else error
    return "ERR UNKNOWN"

def main():
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        command = tokens[0]
        if command in ("EXIT", "QUIT"):
            break
        args = Args([]) if command == "INSPECT" and tokens[1:] == ["history"] else parse_args(tokens[1:])
        if args is None:
            print("ERR SYNTAX")
            continue
        try:
            print(route(engine, journal, repo, command, args))
        except Exception:
            print("ERR INTERNAL")

if __name__ == "__main__":
    main()
