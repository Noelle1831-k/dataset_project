"""State transitions: variable creation plus sample insert/delete invariants."""

from parser import is_name, parse_index, parse_value


def failure(code):
    return ["ERR " + code]


def command_var(store, history, args):
    if len(args) != 2:
        return failure("SYNTAX")
    name = args[0]
    group = args[1]
    if not is_name(name) or not is_name(group):
        return failure("NAME")
    if store.lookup(name) is not None:
        return failure("EXISTS")
    history.record("VAR", store)
    store.create(name, group)
    return ["OK VAR " + name + " " + group]


def command_add(store, history, args):
    if len(args) != 3:
        return failure("SYNTAX")
    name = args[0]
    index = parse_index(args[1])
    value = parse_value(args[2])
    if index is None or value is None:
        return failure("RANGE")
    var = store.lookup(name)
    if var is None:
        return failure("NOENT")
    replaced = var.find_sample(index) >= 0
    if not replaced and var.count() >= 50:
        return failure("CAP")
    history.record("ADD", store)
    if not var.put_sample(index, value):
        return failure("CAP")
    return ["OK ADD " + name + " " + str(index) + " " + str(value) + " n=" + str(var.count())]


def command_del(store, history, args):
    if len(args) != 2:
        return failure("SYNTAX")
    name = args[0]
    index = parse_index(args[1])
    if index is None:
        return failure("RANGE")
    var = store.lookup(name)
    if var is None:
        return failure("NOENT")
    if var.find_sample(index) < 0:
        return failure("NOENT")
    history.record("DEL", store)
    var.drop_sample(index)
    return ["OK DEL " + name + " " + str(index) + " n=" + str(var.count())]


def command_undo(store, history, args):
    if len(args) != 0:
        return failure("SYNTAX")
    undone = history.undo(store)
    if undone is None:
        return failure("EMPTY")
    return ["UNDO " + undone]
