"""State transitions: CREATE, ADD, UPDATE, DEL with validation."""

from parser import is_ident, parse_int, parse_uint
from history import MAX_HISTORY
from store import MAX_DATASETS, MAX_ROWS, Record


def do_create(store, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    if store.find(name) is not None:
        return "ERR EXISTS"
    if store.count() >= MAX_DATASETS:
        return "ERR TOO_MANY"
    store.create(name)
    return "OK CREATED " + name


def do_add(store, tokens, history):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name) or not is_ident(tokens[2]) or not is_ident(tokens[3]):
        return "ERR BAD_ARG"
    value = parse_int(tokens[4])
    if value is None:
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    if dataset.size() >= MAX_ROWS:
        return "ERR FULL"
    if history.size() >= MAX_HISTORY:
        return "ERR FULL"
    rid = store.allocate(dataset)
    record = Record(rid, tokens[2], tokens[3], value)
    dataset.records.append(record)
    history.push({
        "kind": "add",
        "ds": name,
        "rid": rid,
        "prev_next_id": rid,
    })
    return "OK ADDED " + str(rid)


def do_update(store, tokens, history):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    rid = parse_uint(tokens[2])
    if rid is None or rid == 0:
        return "ERR BAD_ARG"
    index = store.row_index(dataset, rid)
    if index < 0:
        return "ERR NO_ID"
    field = tokens[3]
    if field not in ("name", "group", "value"):
        return "ERR BAD_FIELD"
    if field == "value":
        new_value = parse_int(tokens[4])
        if new_value is None:
            return "ERR BAD_ARG"
    else:
        if not is_ident(tokens[4]):
            return "ERR BAD_ARG"
        new_value = tokens[4]
    record = dataset.records[index]
    if field == "name":
        old_value = record.name
        record.name = new_value
    elif field == "group":
        old_value = record.group
        record.group = new_value
    else:
        old_value = record.value
        record.value = new_value
    history.push({
        "kind": "update",
        "ds": name,
        "rid": rid,
        "field": field,
        "old": old_value,
    })
    return "OK UPDATED " + str(rid) + " " + field


def do_delete(store, tokens, history):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    rid = parse_uint(tokens[2])
    if rid is None or rid == 0:
        return "ERR BAD_ARG"
    index = store.row_index(dataset, rid)
    if index < 0:
        return "ERR NO_ID"
    record = store.remove_at(dataset, index)
    history.push({
        "kind": "del",
        "ds": name,
        "rid": rid,
        "pos": index,
        "record": record,
    })
    return "OK DELETED " + str(rid)
