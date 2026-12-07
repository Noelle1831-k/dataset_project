"""stdin/stdout command router for the office conversion engine."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import journal
import lexer
import metrics
import ops
import registry
import search


def emit_error(code):
    print("ERR " + code)


def mutate(command, args, engine, log, store):
    before = store.snapshot()
    if command == "REGISTER":
        code, data = engine.register(args)
    elif command == "UPDATE":
        code, data = engine.update(args)
    elif command == "REMOVE":
        code, data = engine.remove(args)
    else:
        code, data = engine.convert(args)
    if code:
        emit_error(code)
        return
    log.capture(before)
    if command == "REGISTER":
        print("OK REGISTER id=" + data["id"])
    elif command == "UPDATE":
        print("OK UPDATE id={} changes={}".format(data["id"], data["changes"]))
    elif command == "REMOVE":
        print("OK REMOVE id=" + data["id"])
    else:
        print("OK CONVERT id={} score={} status=converted".format(data["id"], data["score"]))


def main():
    store = registry.Registry()
    engine = ops.OperationEngine(store)
    log = journal.JournalLog()
    searcher = search.SearchService(store)
    for raw in sys.stdin:
        command, args = lexer.parse_cmd(raw)
        if command is None:
            continue
        if command in ("EXIT", "QUIT"):
            if args:
                emit_error("BAD_SYNTAX")
                continue
            break
        if command in ("REGISTER", "UPDATE", "REMOVE", "CONVERT"):
            mutate(command, args, engine, log, store)
        elif command == "ROLLBACK":
            if len(args) > 1:
                emit_error("BAD_SYNTAX")
            elif len(args) == 1 and lexer.decode_int(args[0], 1, 50) is None:
                emit_error("BAD_ARG")
            elif log.depth() == 0:
                emit_error("EMPTY")
            else:
                steps = lexer.decode_int(args[0], 1, 50) if args else 1
                if log.rollback(store, steps) is None:
                    emit_error("BAD_ARG")
                else:
                    print("OK ROLLBACK steps={} records={}".format(steps, store.count()))
        elif command == "FILTER":
            code, data = searcher.run(args)
            if code:
                emit_error(code)
            else:
                for record in data[0]:
                    print(metrics.render_record(record))
                print("OK FILTER n={}".format(data[1]))
        elif command == "REPORT":
            if args:
                emit_error("BAD_SYNTAX")
            else:
                print(metrics.render_metrics(store, log.depth()))
        elif command == "INSPECT":
            if len(args) != 1:
                emit_error("BAD_SYNTAX")
            else:
                ident = lexer.decode_id(args[0])
                record = store.get(ident) if ident is not None else None
                if record is None:
                    emit_error("NOT_FOUND")
                else:
                    print(metrics.render_record(record).replace("REC", "ITEM", 1))
        else:
            emit_error("BAD_SYNTAX")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
