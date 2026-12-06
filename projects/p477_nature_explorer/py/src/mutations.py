"""State-changing commands and their validation rules."""

from parser import (is_field, is_habitat, is_kind, parse_id, parse_int,
                    valid_name)


def _error(code):
    print("ERR " + code)


def cmd_add(store, history, args):
    if len(args) != 5:
        _error("ARG")
        return
    kind, habitat, rarity_text, count_text, name = args
    rarity = parse_int(rarity_text)
    count = parse_int(count_text)
    if rarity is None or count is None or not valid_name(name):
        _error("ARG")
        return
    if (not is_kind(kind)) or (not is_habitat(habitat)):
        _error("DOMAIN")
        return
    if rarity < 1 or rarity > 100 or count < 1 or count > 999:
        _error("DOMAIN")
        return
    entity = store.add(kind, habitat, rarity, count, name)
    if entity is None:
        _error("LIMIT")
        return
    history.record_add(entity.id)
    print("OK " + str(entity.id))


def cmd_update(store, history, args):
    if len(args) != 3:
        _error("ARG")
        return
    ident = parse_id(args[0])
    if ident is None:
        _error("ARG")
        return
    index = store.find_index(ident)
    if index < 0:
        _error("MISSING")
        return
    field = args[1]
    value = args[2]
    if not is_field(field):
        _error("DOMAIN")
        return
    before = store.items[index].clone()
    updated = before.clone()
    if field == "kind":
        if not is_kind(value):
            _error("DOMAIN")
            return
        updated.kind = value
    elif field == "habitat":
        if not is_habitat(value):
            _error("DOMAIN")
            return
        updated.habitat = value
    elif field == "rarity":
        number = parse_int(value)
        if number is None:
            _error("ARG")
            return
        if number < 1 or number > 100:
            _error("DOMAIN")
            return
        updated.rarity = number
    elif field == "count":
        number = parse_int(value)
        if number is None:
            _error("ARG")
            return
        if number < 1 or number > 999:
            _error("DOMAIN")
            return
        updated.count = number
    else:
        if not valid_name(value):
            _error("ARG")
            return
        updated.name = value
    history.record_update(index, before)
    store.replace(index, updated)
    print("OK " + str(ident))


def cmd_delete(store, history, args):
    if len(args) != 1:
        _error("ARG")
        return
    ident = parse_id(args[0])
    if ident is None:
        _error("ARG")
        return
    index = store.find_index(ident)
    if index < 0:
        _error("MISSING")
        return
    removed = store.remove_index(index)
    history.record_delete(index, removed)
    print("OK " + str(ident))
