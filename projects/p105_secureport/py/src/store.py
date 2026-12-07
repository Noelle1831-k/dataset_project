"""Port registry container: capacity control, indexing and record lifecycle."""

import parser


def new_port(pid, port, proto, action, score):
    return {
        "id": pid,
        "port": port,
        "proto": proto,
        "action": action,
        "score": score,
        "hits": 0,
        "accepted": 0,
        "denied": 0,
        "bytes": 0,
    }


def new_store():
    return {"ports": [], "capacity": parser.MAX_PORTS}


def find_by_id(store, pid):
    for item in store["ports"]:
        if item["id"] == pid:
            return item
    return None


def find_by_binding(store, port, proto):
    for item in store["ports"]:
        if item["port"] == port and item["proto"] == proto:
            return item
    return None


def index_of(store, pid):
    ports = store["ports"]
    for index in range(len(ports)):
        if ports[index]["id"] == pid:
            return index
    return -1


def count_ports(store):
    return len(store["ports"])


def is_full(store):
    return len(store["ports"]) >= store["capacity"]


def insert_port(store, item):
    store["ports"].append(item)
    return item


def remove_port(store, pid):
    index = index_of(store, pid)
    if index < 0:
        return None
    return store["ports"].pop(index)


def replace_port(store, pid, snapshot):
    index = index_of(store, pid)
    if index < 0:
        return None
    restored = dict(snapshot)
    restored["id"] = pid
    store["ports"][index] = restored
    return restored


def copy_port(item):
    return dict(item)


def all_ports(store):
    return store["ports"]
