"""Node/edge state transitions with history recording and status codes."""

from store import Node
from history import HIST_ADD, HIST_DEL, HIST_DEP, HIST_UNDEP

M_OK = 0
M_DUP = 1
M_NOTFOUND = 2
M_NOEDGE = 3
M_FULL = 4
M_SELF = 5


def insert_node(store, history, nid, name, kind, loc):
    if store.has_node(nid):
        return M_DUP
    node = Node(nid, name, kind, loc)
    if not store.add_node(node):
        return M_FULL
    history.record(HIST_ADD, (nid,))
    return M_OK


def link_nodes(store, history, src, dst):
    if src == dst:
        return M_SELF
    if not store.has_node(src) or not store.has_node(dst):
        return M_NOTFOUND
    if store.has_edge(src, dst):
        return M_DUP
    if not store.add_edge(src, dst):
        return M_FULL
    history.record(HIST_DEP, (src, dst))
    return M_OK


def unlink_nodes(store, history, src, dst):
    if src == dst:
        return M_SELF
    if not store.has_node(src) or not store.has_node(dst):
        return M_NOTFOUND
    if not store.drop_edge(src, dst):
        return M_NOEDGE
    history.record(HIST_UNDEP, (src, dst))
    return M_OK


def delete_node(store, history, nid):
    node = store.get(nid)
    if node is None:
        return M_NOTFOUND, 0
    incident = []
    for edge in store.edges:
        if edge[0] == nid or edge[1] == nid:
            incident.append((edge[0], edge[1]))
    removed = store.drop_incident(nid)
    store.drop_node(nid)
    history.record(HIST_DEL, ((nid, node.name, node.kind, node.loc), incident))
    return M_OK, removed
