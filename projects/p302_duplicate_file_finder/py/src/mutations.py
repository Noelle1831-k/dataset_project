"""State transitions for files, including history capture."""

from parser import parse_id, parse_record


def add_file(store, history, args):
    record = parse_record(args)
    if record is None:
        return "ERR ARG"
    if not store.insert(record):
        return "ERR CONFLICT"
    history.record("ADD", record)
    return "OK ADD %d" % record["id"]


def update_file(store, history, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    record = parse_record(args)
    if record is None:
        return "ERR ARG"
    old = store.find(record["id"])
    if old is None:
        return "ERR NOTFOUND"
    history.record("UPDATE", old)
    store.replace(record)
    return "OK UPDATE %d" % record["id"]


def delete_file(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    ident = parse_id(args[0])
    if ident is None:
        return "ERR ARG"
    removed = store.remove(ident)
    if removed is None:
        return "ERR NOTFOUND"
    history.record("DELETE", removed)
    return "OK DELETE %d" % ident
