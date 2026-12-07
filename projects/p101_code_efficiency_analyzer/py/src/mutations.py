"""Record create/update/delete transitions with validation and undo hooks."""

import parser
import history
import ranking
import store


def cmd_add(table, journal, args):
    if len(args) != 5:
        print("ERR SYNTAX")
        return
    rid = args[0]
    name = args[1]
    if not parser.valid_id(rid) or not parser.valid_name(name):
        print("ERR ARG")
        return
    n = parser.parse_int(args[2])
    ops = parser.parse_int(args[3])
    space = parser.parse_int(args[4])
    if n is None or ops is None or space is None:
        print("ERR ARG")
        return
    if not parser.in_metric_bounds("n", n):
        print("ERR ARG")
        return
    if not parser.in_metric_bounds("ops", ops):
        print("ERR ARG")
        return
    if not parser.in_metric_bounds("space", space):
        print("ERR ARG")
        return
    record = store.Record(rid, name, n, ops, space)
    if not table.insert(record):
        print("ERR DUP")
        return
    journal.push(history.record_add(rid))
    print("OK ADD %s %d %s" % (rid, ranking.score_of(record), ranking.band_of(record)))


def cmd_update(table, journal, args):
    if len(args) != 3:
        print("ERR SYNTAX")
        return
    rid = args[0]
    if not parser.valid_id(rid):
        print("ERR ARG")
        return
    field = parser.field_of(args[1])
    if field is None:
        print("ERR ARG")
        return
    value = parser.parse_int(args[2])
    if value is None or not parser.in_metric_bounds(field, value):
        print("ERR ARG")
        return
    record = table.find(rid)
    if record is None:
        print("ERR NOTFOUND")
        return
    old_value = record.get(field)
    if old_value != value:
        record.set(field, value)
        journal.push(history.record_update(rid, field, old_value))
    print("OK UPDATE %s %s %d %d" % (rid, field, value, ranking.score_of(record)))


def cmd_del(table, journal, args):
    if len(args) != 1:
        print("ERR SYNTAX")
        return
    rid = args[0]
    if not parser.valid_id(rid):
        print("ERR ARG")
        return
    index = table.find_index(rid)
    if index < 0:
        print("ERR NOTFOUND")
        return
    record = table.remove_at(index)
    journal.push(history.record_delete(record))
    print("OK DEL %s %d" % (rid, table.count()))


def cmd_undo(table, journal, args):
    if len(args) != 0:
        print("ERR SYNTAX")
        return
    entry = journal.pop()
    if entry is None:
        print("ERR STATE")
        return
    if entry.kind == history.KIND_ADD:
        index = table.find_index(entry.rid)
        if index >= 0:
            table.remove_at(index)
    elif entry.kind == history.KIND_UPDATE:
        record = table.find(entry.rid)
        if record is not None:
            record.set(entry.field, entry.old_value)
    else:
        table.restore(entry.record.copy())
    print("OK UNDO %s %s %d" % (entry.kind, entry.rid, table.count()))
