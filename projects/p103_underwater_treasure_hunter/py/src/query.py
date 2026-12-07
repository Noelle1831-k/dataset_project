"""Read-only state views and deterministic protocol formatting."""

import store


def revealed_count(state, index):
    site_id = store.SITES[index]["id"]
    total = 0
    for item_index in range(len(store.TREASURES)):
        item = store.TREASURES[item_index]
        if item["site"] == site_id and state["revealed"][item_index]:
            total += 1
    return total


def print_site(state, index):
    site = store.SITES[index]
    print("SITE %s depth=%d hazard=%d state=%s revealed=%d available=%d visits=%d" % (
        site["id"], site["depth"], site["hazard"], store.site_state(state, index),
        revealed_count(state, index), store.available_count(state, index),
        state["visits"][index]))


def query_command(state, args):
    if not args:
        print("ERR ARG")
        return
    kind = args[0]
    if kind == "STATUS" and len(args) == 1:
        used = store.used_weight(state)
        site_id = "NONE" if state["current"] is None else store.SITES[state["current"]]["id"]
        print("STATUS site=%s oxygen=%d capacity=%d used=%d score=%d actions=%d undos=%d dives=%d scans=%d" % (
            site_id, state["oxygen"], state["capacity"], used, state["score"],
            state["ops"], state["undos"], state["dives"], state["scans"]))
        return
    if kind == "SITES" and len(args) == 1:
        print("SITES count=%d" % len(store.SITES))
        for index in range(len(store.SITES)):
            print_site(state, index)
        return
    if kind == "SITE" and len(args) == 2:
        index = store.find_site(args[1])
        if index is None:
            print("ERR SITE")
            return
        print_site(state, index)
        return
    if kind == "TREASURE" and len(args) == 2:
        index = store.find_treasure(args[1])
        if index is None:
            print("ERR ID")
            return
        item = store.TREASURES[index]
        print("TREASURE %s site=%s value=%d weight=%d status=%s" % (
            item["id"], item["site"], item["value"], item["weight"],
            store.treasure_state(state, index)))
        return
    if kind == "INVENTORY" and len(args) == 1:
        count = 0
        value_sum = 0
        weight_sum = 0
        for index in range(len(store.TREASURES)):
            if state["collected"][index]:
                count += 1
                value_sum += store.TREASURES[index]["value"]
                weight_sum += store.TREASURES[index]["weight"]
        print("INVENTORY count=%d value=%d weight=%d" % (count, value_sum, weight_sum))
        for index in range(len(store.TREASURES)):
            if state["collected"][index]:
                item = store.TREASURES[index]
                print("ITEM %s value=%d weight=%d" % (item["id"], item["value"], item["weight"]))
        return
    print("ERR ARG")
