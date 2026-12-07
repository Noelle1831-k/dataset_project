"""State transitions for dives, scans, collection and initialization."""

import history
import store


def init_command(oxygen, capacity):
    state = store.create_state(oxygen, capacity)
    print("OK INIT oxygen=%d capacity=%d" % (oxygen, capacity))
    return state


def dive_command(state, site_id):
    site_index = store.find_site(site_id)
    if site_index is None:
        print("ERR SITE")
        return
    site = store.SITES[site_index]
    cost = site["depth"] // 10 + site["hazard"]
    if state["oxygen"] < cost:
        print("ERR OXYGEN")
        return
    history.push_history(state)
    state["oxygen"] -= cost
    state["current"] = site_index
    state["visits"][site_index] += 1
    state["dives"] += 1
    state["ops"] += 1
    print("OK DIVE %s oxygen=%d" % (site["id"], state["oxygen"]))


def scan_command(state):
    if state["current"] is None:
        print("ERR NO_SITE")
        return
    site_id = store.SITES[state["current"]]["id"]
    target = None
    for index in range(len(store.TREASURES)):
        item = store.TREASURES[index]
        if item["site"] == site_id:
            if not state["revealed"][index] and not state["collected"][index]:
                target = index
                break
    if target is None:
        print("ERR EXHAUSTED")
        return
    cost = 2 + store.SITES[state["current"]]["hazard"]
    if state["oxygen"] < cost:
        print("ERR OXYGEN")
        return
    history.push_history(state)
    state["oxygen"] -= cost
    state["revealed"][target] = True
    state["scans"] += 1
    state["ops"] += 1
    print("OK SCAN %s oxygen=%d" % (store.TREASURES[target]["id"], state["oxygen"]))


def collect_command(state, treasure_id):
    if state["current"] is None:
        print("ERR NO_SITE")
        return
    index = store.find_treasure(treasure_id)
    if index is None:
        print("ERR ID")
        return
    item = store.TREASURES[index]
    site_id = store.SITES[state["current"]]["id"]
    if item["site"] != site_id:
        print("ERR SITE")
        return
    if state["collected"][index]:
        print("ERR COLLECTED")
        return
    if not state["revealed"][index]:
        print("ERR HIDDEN")
        return
    cost = (item["weight"] + 1) // 2
    if state["oxygen"] < cost:
        print("ERR OXYGEN")
        return
    used = store.used_weight(state)
    if used + item["weight"] > state["capacity"]:
        print("ERR CAPACITY")
        return
    history.push_history(state)
    state["oxygen"] -= cost
    state["collected"][index] = True
    state["score"] += item["value"]
    state["ops"] += 1
    print("OK COLLECT %s value=%d oxygen=%d used=%d" % (
        item["id"], item["value"], state["oxygen"], store.used_weight(state)))
