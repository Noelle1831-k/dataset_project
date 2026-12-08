"""Command router and deterministic stdin-to-stdout CLI loop."""

import sys
import journal
import lexer
import metrics
import ops
import registry
import search


def rollback(registry_obj, log, values):
    """Undo a LIFO batch of mutations and restore their revision marks."""
    lexer.reject_unknown(values, {"steps"})
    steps = lexer.parse_int(values, "steps", 1, 1000, required=True)
    if not log.can_rollback(steps):
        raise lexer.LexError("E_ROLLBACK", "not enough journal entries")
    revision = registry_obj.revision
    for _ in range(steps):
        entry = log.pop()
        if entry.kind == "create":
            registry_obj.remove_any(entry.rid)
        else:
            registry_obj.put(entry.before)
        revision = entry.revision_before
    registry_obj.revision = revision
    return ["OK ROLLBACK steps=%d rev=%d" % (steps, revision)]


def dispatch(line, registry_obj, log, engine):
    """Route one line and return output lines, or None to stop the loop."""
    verb, values = lexer.tokenize(line)
    if verb in ("EXIT", "QUIT"):
        if values:
            raise lexer.LexError("E_SYNTAX", "exit takes no arguments")
        return None
    if verb == "CREATE":
        return engine.create(values)
    if verb == "UPDATE":
        return engine.update(values)
    if verb == "REMOVE":
        return engine.remove(values)
    if verb == "GENERATE":
        return engine.generate(values)
    if verb == "FILTER":
        return metrics.render_filter(search.filter_recipes(registry_obj, values))
    if verb == "RANK":
        lexer.reject_unknown(values, {"limit"})
        limit = lexer.parse_int(values, "limit", 1, 20, required=True)
        ordered = search.rank_recipes(registry_obj, values, limit)
        return metrics.render_rank(ordered, registry_obj.size())
    if verb == "ROLLBACK":
        return rollback(registry_obj, log, values)
    raise lexer.LexError("E_CMD", "unknown command " + verb)


def main():
    """Read the protocol until EOF or an exit command."""
    store = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(store, log)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            result = dispatch(line, store, log, engine)
            if result is None:
                break
            for output in result:
                print(output)
        except lexer.LexError as exc:
            print("ERR " + exc.code)
        except Exception:
            print("ERR E_STATE")


if __name__ == "__main__":
    main()
