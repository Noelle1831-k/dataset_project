"""Command router and stdin-to-stdout loop for the RSVP tracker."""

import sys
import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def _keys(pairs, names):
    return lexer.require_keys(pairs, names)


def route(line, engine, registry_obj, log):
    """Resolve one command into output lines and a termination flag."""
    tokens = lexer.split_line(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return [], True
    pairs = lexer.parse_pairs(tokens[1:])
    if pairs is None:
        return ["ERR SYNTAX"], False
    if command == "CREATE":
        if not _keys(pairs, ("event", "capacity")):
            return ["ERR ARG"], False
        event_id = pairs["event"]
        capacity = lexer.parse_int(pairs["capacity"], 1, domain.MAX_CAPACITY)
        if not lexer.valid_id(event_id) or capacity is None:
            return ["ERR ARG"], False
        code, _ = engine.create_event(event_id, capacity)
        if code:
            return [code], False
        log.discard(event_id)
        log.record(event_id, None)
        return ["OK event=%s capacity=%d" % (event_id, capacity)], False
    if command == "RSVP":
        if not _keys(pairs, ("event", "guest", "status")):
            return ["ERR ARG"], False
        event_id, guest, status = pairs["event"], pairs["guest"], pairs["status"]
        if not lexer.valid_id(event_id) or not lexer.valid_id(guest):
            return ["ERR ARG"], False
        if not lexer.valid_status(status):
            return ["ERR ARG"], False
        code, snapshot = engine.apply_rsvp(event_id, guest, status)
        if code:
            return [code], False
        log.record(event_id, snapshot)
        return ["OK event=%s guest=%s status=%s" % (event_id, guest, status)], False
    if command == "CANCEL":
        if not _keys(pairs, ("event", "guest")):
            return ["ERR ARG"], False
        event_id, guest = pairs["event"], pairs["guest"]
        if not lexer.valid_id(event_id) or not lexer.valid_id(guest):
            return ["ERR ARG"], False
        code, snapshot = engine.cancel_rsvp(event_id, guest)
        if code:
            return [code], False
        log.record(event_id, snapshot)
        return ["OK event=%s guest=%s" % (event_id, guest)], False
    if command == "ROLLBACK":
        if not _keys(pairs, ("event", "steps")):
            return ["ERR ARG"], False
        event_id = pairs["event"]
        steps = lexer.parse_int(pairs["steps"], 1, domain.MAX_ROLLBACK)
        if not lexer.valid_id(event_id) or steps is None:
            return ["ERR ARG"], False
        code, count = log.rollback(registry_obj, event_id, steps)
        if code:
            return [code], False
        return ["OK event=%s count=%d" % (event_id, count)], False
    if command == "FILTER":
        if not _keys(pairs, ("event", "status")):
            return ["ERR ARG"], False
        event_id, status = pairs["event"], pairs["status"]
        if not lexer.valid_id(event_id) or not lexer.valid_status(status):
            return ["ERR ARG"], False
        code, guests = search.filter_reservations(registry_obj, event_id, status)
        if code:
            return [code], False
        if not guests:
            return ["OK count=0"], False
        return ["guest=%s status=%s" % (guest, status) for guest in guests], False
    if command == "REPORT":
        if not _keys(pairs, ("event",)):
            return ["ERR ARG"], False
        event_id = pairs["event"]
        if not lexer.valid_id(event_id):
            return ["ERR ARG"], False
        event = registry_obj.get(event_id)
        if event is None:
            return ["ERR NOT_FOUND"], False
        return [metrics.format_report(metrics.event_report(event))], False
    if command == "LEADERBOARD":
        if not _keys(pairs, ()):
            return ["ERR ARG"], False
        rows = search.leaderboard(registry_obj)
        if not rows:
            return ["ERR EMPTY"], False
        return [metrics.format_rank(index + 1, row) for index, row in enumerate(rows)], False
    return ["ERR COMMAND"], False


def main():
    engine = ops.OperationEngine(registry.Registry())
    log = journal.JournalLog()
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        try:
            lines, stop = route(line, engine, engine.registry, log)
        except Exception:
            lines, stop = ["ERR INTERNAL"], False
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
