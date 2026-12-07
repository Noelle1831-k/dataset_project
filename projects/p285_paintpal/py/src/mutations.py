"""State-changing commands and their history policy."""

import parser
import history
import store as store_mod


def add_stroke(store, args):
    item, err = parser.parse_stroke(args)
    if err:
        return [err]
    if store_mod.find_item(store, item["id"]) is not None:
        return ["ERR DUPLICATE"]
    store_mod.insert_item(store, item)
    history.record(store, "ADD", item["id"], item)
    return ["OK STROKE " + item["id"]]


def modify_stroke(store, args):
    ident, value, err = parser.parse_modify(args)
    if err:
        return [err]
    item = store_mod.find_item(store, ident)
    if item is None:
        return ["ERR NOTFOUND"]
    if item[args[1]] == value:
        return ["OK MODIFY " + ident]
    previous = store_mod.copy_item(item)
    item[args[1]] = value
    history.record(store, "UPDATE", ident, previous)
    return ["OK MODIFY " + ident]


def delete_stroke(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    ident = args[0]
    if not parser.valid_id(ident):
        return ["ERR ID"]
    item = store_mod.find_item(store, ident)
    if item is None:
        return ["ERR NOTFOUND"]
    previous = store_mod.copy_item(item)
    store_mod.remove_item(store, ident)
    history.record(store, "DELETE", ident, previous)
    return ["OK DELETE " + ident]
