"""State transitions for lists and items plus their validation guards."""

import history
import parser
import store


def handle_list_add(tokens):
    if len(tokens) != 4:
        print("ERR ARG")
        return
    list_id = parser.require_int(tokens[1], 1, 1000000)
    if list_id is None:
        return
    if not parser.valid_word(tokens[2], 24):
        print("ERR NAME")
        return
    capacity = parser.parse_capacity(tokens[3])
    if capacity is None:
        return
    if store.find_list(list_id) is not None:
        print("ERR LIST_EXISTS")
        return
    if len(store.lists) >= store.MAX_LISTS:
        print("ERR CAPACITY")
        return
    store.add_list(list_id, tokens[2], capacity)
    history.push_list_add(list_id)
    print("OK LIST %d %d" % (list_id, capacity))


def handle_item_add(tokens):
    if len(tokens) != 9:
        print("ERR ARG")
        return
    item_id = parser.require_int(tokens[1], 1, 1000000)
    if item_id is None:
        return
    list_id = parser.require_int(tokens[2], 1, 1000000)
    if list_id is None:
        return
    if not parser.valid_word(tokens[3], 24):
        print("ERR NAME")
        return
    if not parser.valid_word(tokens[4], 16):
        print("ERR NAME")
        return
    qty = parser.require_int(tokens[5], 1, 999)
    if qty is None:
        return
    price = parser.require_int(tokens[6], 0, 100000000)
    if price is None:
        return
    zone = parser.parse_zone(tokens[7])
    if zone is None:
        return
    priority = parser.parse_priority(tokens[8])
    if priority is None:
        return
    target = store.find_list(list_id)
    if target is None:
        print("ERR NO_LIST")
        return
    if store.find_item(item_id) is not None:
        print("ERR ITEM_EXISTS")
        return
    if store.count_in_list(list_id) >= target["capacity"]:
        print("ERR CAPACITY")
        return
    item = store.make_item(item_id, list_id, tokens[3], tokens[4], qty, price, zone, priority, 0)
    store.add_item(item)
    history.push_item_add(item_id)
    print("OK ITEM %d %d" % (item_id, list_id))


def handle_item_update(tokens):
    if len(tokens) != 5:
        print("ERR ARG")
        return
    item_id = parser.require_int(tokens[1], 1, 1000000)
    if item_id is None:
        return
    qty = parser.require_int(tokens[2], 1, 999)
    if qty is None:
        return
    price = parser.require_int(tokens[3], 0, 100000000)
    if price is None:
        return
    priority = parser.parse_priority(tokens[4])
    if priority is None:
        return
    item = store.find_item(item_id)
    if item is None:
        print("ERR NO_ITEM")
        return
    history.push_item_update(item)
    item["qty"] = qty
    item["price"] = price
    item["priority"] = priority
    print("OK UPDATE %d %d %d %d" % (item_id, qty, price, priority))


def handle_item_remove(tokens):
    if len(tokens) != 2:
        print("ERR ARG")
        return
    item_id = parser.require_int(tokens[1], 1, 1000000)
    if item_id is None:
        return
    item = store.find_item(item_id)
    if item is None:
        print("ERR NO_ITEM")
        return
    history.push_item_remove(item)
    store.remove_item(item_id)
    print("OK REMOVE %d" % item_id)


def handle_check(tokens):
    if len(tokens) != 2:
        print("ERR ARG")
        return
    item_id = parser.require_int(tokens[1], 1, 1000000)
    if item_id is None:
        return
    item = store.find_item(item_id)
    if item is None:
        print("ERR NO_ITEM")
        return
    if item["done"] == 1:
        print("ERR ALREADY_DONE")
        return
    item["done"] = 1
    history.push_check(item_id)
    print("OK CHECK %d" % item_id)
